/* File : example.cxx */

//#include "foxit_rdk_napi_share.h"

#include "example.h"
#include <napi/native_api.h>
#include <iostream>


#define M_PI 3.14159265358979323846

Util beforeMainInstance;
bool Util::IsMainThread() {return std::this_thread::get_id() == beforeMainInstance.mainThreadId;}

/* Move the shape to a new location */
void Shape::move(double dx, double dy) {
  x += dx;
  y += dy;
}

int Shape::nshapes = 0;

double Circle::area() {
  return M_PI*radius*radius;
}

double Circle::perimeter() {
  return 2*M_PI*radius;
}

double Square::area() {
  return width*width;
}

double Square::perimeter() {
  return 4*width;
}

int SWIG_AsVal_int (Napi::Value valRef, int* val)
{
  if (!valRef.IsNumber()) {
    return 1;
  }
  if (val) {
    Napi::Number num = valRef.ToNumber();
    
//    NAPI_CHECK_RESULT(valRef.ToNumber(), num);
    *val = static_cast<int>(num.Int32Value());
  }
  return 0;
  goto fail;
fail:
  return 1;
}


int SwigCallback::toTs() {
  
  bool ret;
  auto getCurEnvArgsFunc = [this](Napi::Env env) -> std::vector<Napi::Value> {
    Napi::HandleScope scope(env);
    return {};
  };
  auto callFunCompleted = [this, &ret](Napi::Value result) -> void {
    
  };
  SafeThreadCall(__func__, getCurEnvArgsFunc, callFunCompleted);
  return ret;
}

double CircleError::area() {
  return M_PI*radius*radius;
}

double CircleError::perimeter() {
  return 2*M_PI*radius;
}

#ifdef NDEBUG
#define DEBUG_ASSERT(condition, message) ((void)0)
#else
#define DEBUG_ASSERT(condition, message) \
    do { \
        if (!(condition)) { \
            std::cerr << "DEBUG ASSERT: " << message << "\n" \
                      << "File: " << __FILE__ << ":" << __LINE__ << std::endl; \
            std::abort(); \
        } \
    } while (false)
#endif

#pragma region callback begin

SwigDirector::SwigDirector(Napi::Value valRef) {
    if (valRef.IsObject()){
      tsThreadId_ = std::this_thread::get_id();
      Napi::Env env = valRef.Env();
      Napi::HandleScope scope(env);
      Napi::Object object = valRef.ToObject();
      
      ref_ = Napi::Persistent(object);
          
      if (object.isSendable()){
          napi_value undefined;
          napi_get_undefined(env, &undefined);
          napi_status ret = napi_serialize(env, object, undefined, undefined, &sendableData);
          if (ret != napi_ok) {
              sendableData = nullptr;
          }
      }
      tsfn_ = Napi::ThreadSafeFunction::New(
          env,
          Napi::Function(), // 空的 JavaScript 函数
          "ThreadSafeFunction",
          0,  // 无限制的队列大小
          1,  // 初始线程数
          [](Napi::Env) {} // 最终izer
      );
    }

}

SwigDirector::~SwigDirector() { 
    if (sendableData) {
        napi_status ret = napi_delete_serialization_data(ref_.Env(), sendableData);
        if (ret != napi_ok) {
            sendableData = nullptr;
        }
        sendableData = nullptr;
    }
    ref_.Reset();
    if (tsfn_) {
      tsfn_.Release(); 
      tsfn_ = nullptr;
    }
}

void SwigDirector::CallFunction(const std::string str_function, const GetCurEnvArgsFunc& getCurEnvArgsFunc, const CallFunCompleted &callFunCompleted, bool someThread) {
  napi_env env = nullptr;
  Napi::Object tsObj;
  if (!someThread && sendableData){
    napi_status ret = napi_create_ark_runtime(&env);
    if (ret != napi_ok) {
        SafeThreadCallViaTSFN(str_function, getCurEnvArgsFunc, callFunCompleted);
        return;
    }

    napi_value result = nullptr;
    ret = napi_deserialize(env, sendableData, &result);
    if (ret != napi_ok) {
        SafeThreadCallViaTSFN(str_function, getCurEnvArgsFunc, callFunCompleted);
        return;
    }
     tsObj = Napi::Object(env, result);
  }else{
     tsObj = ref_.Value();
  }
  if (tsObj.Has(str_function)) {
      Napi::Function method_func = tsObj.Get(str_function).As<Napi::Function>();
      std::vector<Napi::Value> args = {};
      if (getCurEnvArgsFunc){
        Napi::Env env = tsObj.Env();
        Napi::HandleScope scope(env);
        args = getCurEnvArgsFunc(tsObj.Env());
      }

      Napi::Value v = method_func.Call(tsObj, args);
      if (callFunCompleted)
        callFunCompleted(v); 
      if (env)
        napi_destroy_ark_runtime(&env);
      return;
  }
  Napi::Value v = tsObj.Env().Undefined();
  if (callFunCompleted)
    callFunCompleted(v);
  if (env)
    napi_destroy_ark_runtime(&env);
}
  
void SwigDirector::SafeThreadCall(const std::string str_function, const GetCurEnvArgsFunc& getCurEnvArgsFunc, const CallFunCompleted &callFunCompleted) {
    // 如果当前线程和TS线程为相同的线程，那么可以认为当前的env相同，直接call
    if (tsThreadId_ == std::this_thread::get_id()) {
        CallFunction(str_function, getCurEnvArgsFunc,  callFunCompleted, true);
    } else {
        // 如果当前线程和TS对象创建的线程不一致，但对象为sendable对象那么也可以在创建env后直接调用，否则使用TSFN同步调用
        if (sendableData){
          CallFunction(str_function, getCurEnvArgsFunc,callFunCompleted);
          return;
        }
        DEBUG_ASSERT(!Util::IsMainThread(), 
                "SafeThreadCall should not be called on main thread for non-sendable objects. "
                "Function: " + str_function); // 如果当前线程为主线程，需要检查，不能在主线程加锁
        SafeThreadCallViaTSFN(str_function, getCurEnvArgsFunc, callFunCompleted);
    }
}

void SwigDirector::SafeThreadCallViaTSFN(const std::string str_function, const GetCurEnvArgsFunc& getCurEnvArgsFunc, const CallFunCompleted &callFunCompleted) {
    if (!tsfn_) {
        throw std::runtime_error("TSFN not initialized");
    }
    auto syncState = std::make_shared<SyncState>();
    
    // 包装调用数据
    auto callData = new CallData{this,str_function, getCurEnvArgsFunc, callFunCompleted, syncState};
    
    napi_status status = tsfn_.BlockingCall(callData, [](Napi::Env env, Napi::Function jsCallback, CallData* data) {
        std::unique_lock<std::mutex> lock(data->syncState->mutex);
        try {
            data->callback->CallFunction(data->str_function, data->getCurEnvArgsFunc, data->callFunCompleted, true);
            data->syncState->promise.set_value();
        } catch (...) {
            data->syncState->exceptionPtr = std::current_exception();
        }
        data->syncState->completed = true;
        data->syncState->cv.notify_one();
        delete data;
    });
    
    if (status != napi_ok) {
        delete callData;
        throw std::runtime_error("TSFN call failed");
    }
    
    // 等待结果
    std::unique_lock<std::mutex> lock(syncState->mutex);
    syncState->cv.wait(lock, [&syncState] { return syncState->completed; });
    
    if (syncState->exceptionPtr) {
        std::rethrow_exception(syncState->exceptionPtr);
    }
    
    return syncState->future.get();
}
 
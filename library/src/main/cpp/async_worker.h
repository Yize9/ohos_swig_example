//
// Created on 2024/11/12.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef CALLBACK_CPP_ASYNC_WORKER_H
#define CALLBACK_CPP_ASYNC_WORKER_H

#include <napi.h>

namespace RDK {

class BaseAsyncWorker : public Napi::AsyncWorker {
    public:
        BaseAsyncWorker(Napi::Function& cb)
            : Napi::AsyncWorker(cb), _deferred(Napi::Promise::Deferred::New(cb.Env())) {
                cancel_ = false;
            }
        BaseAsyncWorker(Napi::Env& env)
            : Napi::AsyncWorker(env), _deferred(Napi::Promise::Deferred::New(env)) {
                cancel_ = false;
            }
  
        ~BaseAsyncWorker() {}

        virtual void Execute() override {}
        Napi::Promise GetPromise() { return _deferred.Promise(); }
        void Resolve(Napi::Value v) { _deferred.Resolve(v); }
        void Reject(Napi::Value v) { _deferred.Reject(v); }
        void Cancel() { cancel_ = true; }
        bool isCancel() { return cancel_;}
    private:
        bool cancel_;
        Napi::Promise::Deferred _deferred;
};
} // namespace RDK

#endif //CALLBACK_CPP_ASYNC_WORKER_H

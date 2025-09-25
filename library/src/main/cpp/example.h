/* File : example.h */

#ifndef EXAMPLE_H
#define EXAMPLE_H

#include "napi.h"
#include <future>
#include <thread>
#include <future>
#include <mutex>
#include <condition_variable>

class SwigDirector {
public:
    SwigDirector(Napi::Value valRef);
    virtual ~SwigDirector();
  
    using GetCurEnvArgsFunc = std::function<std::vector<Napi::Value>(Napi::Env)>;
    using CallFunCompleted = std::function<void(Napi::Value)>;
    void SafeThreadCall(const std::string str_function, const GetCurEnvArgsFunc& mainThreadFunc = nullptr, const CallFunCompleted &callFunCompleted = nullptr);
  
protected :
    std::thread::id tsThreadId_;
    Napi::ObjectReference ref_;
    Napi::ThreadSafeFunction tsfn_ = nullptr;
    void *sendableData = nullptr;
  
private:
    void CallFunction(const std::string str_function, const GetCurEnvArgsFunc& getCurEnvArgsFunc, const CallFunCompleted &callFunCompleted = nullptr, bool someThread = false) ;
    void SafeThreadCallViaTSFN(const std::string str_function, const GetCurEnvArgsFunc& getCurEnvArgsFunc, const CallFunCompleted &callFunCompleted = nullptr);
      struct SyncState {
        std::promise<void> promise;
        std::future<void> future{promise.get_future()};
        std::mutex mutex;
        std::condition_variable cv;
        bool completed = false;
        std::exception_ptr exceptionPtr = nullptr;
    };
    
    struct CallData {
        SwigDirector* callback;
        std::string str_function;
        GetCurEnvArgsFunc getCurEnvArgsFunc;
        CallFunCompleted callFunCompleted;
        std::shared_ptr<SyncState> syncState;
    };
};

class Util{
public: 
    Util() { mainThreadId = std::this_thread::get_id(); }
    static bool IsMainThread();
  private:
    std::thread::id mainThreadId;
};

class Shape {
public:
  Shape() {
    nshapes++;
  }
 ~Shape() {
   nshapes--;
 }
  double  x, y;   
  void    move(double dx, double dy);
  double area() { return 0; }
  double perimeter() { return 0; }
  static int nshapes;
};

class Circle : public Shape {
private:
  double radius;
public:
  Circle(double r) : radius(r) { }
  virtual double area();
  virtual double perimeter();
};

class Square  : public Shape{
private:
  double width;
public:
  Square(double w) : width(w) { }
  virtual double area();
  virtual double perimeter();
};

class Callback {
public:
    Callback() {}
    virtual ~Callback() {}
    virtual int toTs() = 0;
};

class SwigCallback : public Callback, public SwigDirector {
public:
    SwigCallback(Napi::Value valRef):SwigDirector(valRef) {}
    ~SwigCallback() { }
    virtual int toTs() override;
};

class CircleC : public Shape {
private:
    double radius;
    Callback *callback;

public:
    CircleC(Callback *c) : radius(1), callback(c) {} 
    double area() {
        return this->callback->toTs();
        return 3.14159 * radius * radius;
    }
    double perimeter() {
        return 2 * 3.14159 * radius;
    }
};

class CircleError : public Shape {
private:
  double radius;
public:
  CircleError(double r) : radius(r) { 
       if (radius < 0) {
            throw std::invalid_argument("Radius cannot be negative.");
        }

  }
  virtual double area();
  virtual double perimeter();
};

#endif
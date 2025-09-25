/* File : example.i */

%module library

%define CALLBACK_TYPEMAPS(SwigClass, CppClass)

%typemap(in) const CppClass *, CppClass * (SwigClass *) {
  try {
    if ($input.IsObject())
        $1 = new SwigClass($input);
  } catch (...) {
    SWIG_exception_fail(SWIG_UnknownError, "Unknown exception");
  }
}

%typemap(in) const CppClass &, CppClass & (SwigClass *tempCallback = nullptr) {
  try {
    if ($input.IsObject()){
        tempCallback = new SwigClass($input);
        $1 = tempCallback;
    }
  } catch (...) {
    SWIG_exception_fail(SWIG_UnknownError, "Unknown exception");
  }
}
%enddef

CALLBACK_TYPEMAPS(SwigCallback, Callback)

%typemap(default) Napi::CallbackInfo & {
    $1 = const_cast<Napi::CallbackInfo*>(&info);
}

//%insert(runtime) "example.swg";      /* SWIG errors */

%ignore SwigDirector;
%ignore SwigCallback;
%ignore Callback;

%{
#include "example.h"
#include "async_worker.h"

%}

%exception {
    try {
        $action
    } catch (...) {
        SWIG_exception_fail(SWIG_UnknownError, "Unknown exception");
    }
}

%typemap(throws) foxit::Exception %{
    throw _e;
%}

%include "fs_overloadswg.i"
/* Let's just grab the original header file here */
%include "example.h"


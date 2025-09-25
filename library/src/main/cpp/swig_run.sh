#!/bin/sh

basepath=$(cd `dirname $0`; pwd)
find . -type f -name "*.cxx" -exec rm -rf {} \;

find . -type f -name "foxit_rdk_napi_*.h" -exec rm -rf {} \;

MACRO_STRING="-D_SWIG_HARMONY_OS -D_FX_OS_=_FX_LINUX_DESKTOP_ -DFX_MACRO_EX -D_FX_COMPILER_=_FX_GCC_ -D_FX_CPU_=_FX_ARM64_"

swig -c++ -javascript -napi ${MACRO_STRING} -o example_wrap.cxx example.i



# the minimum version of CMake.
cmake_minimum_required(VERSION 3.4.1)
project(MyApplication8)

add_definitions(-DHARMONY_OS -DNAPI_VERSION=8)

set(CMAKE_CXX_FLAGS "-Wall -Wno-unknown-pragmas -g -ggdb -std=c++14 -fPIC ${CMAKE_CXX_FLAGS}")

set(NATIVERENDER_ROOT_PATH ${CMAKE_CURRENT_SOURCE_DIR})
set(THIRDPARTY_PATH ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty)

include_directories(${NATIVERENDER_ROOT_PATH}
                    ${NATIVERENDER_ROOT_PATH}/include
                    ${CMAKE_CURRENT_SOURCE_DIR}/node-addon-api
                    )
include_directories(${THIRDPARTY_PATH}/include)

add_library(library SHARED example.cpp example_wrap.cxx)
##add_library(library SHARED hello.cpp)
target_link_libraries(library PUBLIC libace_napi.z.so hilog_ndk.z)

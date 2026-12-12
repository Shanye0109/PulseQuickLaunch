cmake_minimum_required(VERSION 3.25)
project(PulseQuickLaunch LANGUAGES CXX)

set(PULSE_SDK_INCLUDE "${CMAKE_CURRENT_LIST_DIR}/sdk/native/include" CACHE PATH "Public Pulse SDK include directory")

add_library(com_shanye_quicklaunch SHARED src/plugin.cpp)
target_include_directories(com_shanye_quicklaunch PRIVATE "${PULSE_SDK_INCLUDE}")
target_compile_features(com_shanye_quicklaunch PRIVATE cxx_std_20)
target_link_libraries(com_shanye_quicklaunch PRIVATE shell32)

if(MSVC)
  target_compile_options(com_shanye_quicklaunch PRIVATE /W4 /permissive- /utf-8 /EHsc)
  set_target_properties(com_shanye_quicklaunch PROPERTIES
    MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

set_target_properties(com_shanye_quicklaunch PROPERTIES
  OUTPUT_NAME "com_shanye_quicklaunch"
  PREFIX "")

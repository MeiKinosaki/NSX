cmake_minimum_required(VERSION 3.20)
project(NSX VERSION 0.1.0 LANGUAGES CXX)

if(NOT WIN32)
  message(FATAL_ERROR "NSX frontend currently targets Windows.")
endif()

add_executable(NSX WIN32
  src/frontend/win32_main.cpp
)

target_compile_features(NSX PRIVATE cxx_std_17)
target_compile_definitions(NSX PRIVATE UNICODE _UNICODE WIN32_LEAN_AND_MEAN NOMINMAX)
target_link_libraries(NSX PRIVATE comctl32 shell32 ole32)

if(MSVC)
  target_compile_options(NSX PRIVATE /W4 /permissive- /EHsc)
  set_property(TARGET NSX PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

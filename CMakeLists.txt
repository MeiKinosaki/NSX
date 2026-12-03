cmake_minimum_required(VERSION 3.20)
project(NSX VERSION 0.11.0 LANGUAGES CXX)

if(NOT WIN32)
  message(FATAL_ERROR "NSX frontend currently targets Windows.")
endif()

add_library(nsx_cpu STATIC
  src/core/arm64_cpu.cpp
  src/core/arm64_exceptions.cpp
  src/core/arm64_memory.cpp
  src/core/arm64_mmu.cpp
  src/core/arm64_machine.cpp
  src/core/memory_budget.cpp
  src/core/paged_arm64_memory.cpp
)
target_compile_features(nsx_cpu PUBLIC cxx_std_17)
target_include_directories(nsx_cpu PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src/core)

add_executable(NSX WIN32
  src/frontend/win32_main.cpp
)
target_compile_features(NSX PRIVATE cxx_std_17)
target_compile_definitions(NSX PRIVATE UNICODE _UNICODE WIN32_LEAN_AND_MEAN NOMINMAX)
target_link_libraries(NSX PRIVATE nsx_cpu comctl32 shell32 ole32)

include(CTest)
if(BUILD_TESTING)
  add_executable(nsx_cpu_tests tests/arm64_cpu_tests.cpp)
  target_link_libraries(nsx_cpu_tests PRIVATE nsx_cpu)
  add_test(NAME nsx_cpu_tests COMMAND nsx_cpu_tests)

  add_executable(nsx_memory_tests tests/arm64_memory_tests.cpp)
  target_link_libraries(nsx_memory_tests PRIVATE nsx_cpu)
  add_test(NAME nsx_memory_tests COMMAND nsx_memory_tests)

  add_executable(nsx_mmu_tests tests/arm64_mmu_tests.cpp)
  target_link_libraries(nsx_mmu_tests PRIVATE nsx_cpu)
  add_test(NAME nsx_mmu_tests COMMAND nsx_mmu_tests)

  add_executable(nsx_paged_memory_tests tests/paged_arm64_memory_tests.cpp)
  target_link_libraries(nsx_paged_memory_tests PRIVATE nsx_cpu)
  add_test(NAME nsx_paged_memory_tests COMMAND nsx_paged_memory_tests)

  add_executable(nsx_memory_budget_tests tests/memory_budget_tests.cpp)
  target_link_libraries(nsx_memory_budget_tests PRIVATE nsx_cpu)
  add_test(NAME nsx_memory_budget_tests COMMAND nsx_memory_budget_tests)

  add_executable(nsx_machine_tests tests/arm64_machine_tests.cpp)
  target_link_libraries(nsx_machine_tests PRIVATE nsx_cpu)
  add_test(NAME nsx_machine_tests COMMAND nsx_machine_tests)
endif()

if(MSVC)
  target_compile_options(nsx_cpu PRIVATE /W4 /permissive- /EHsc)
  target_compile_options(NSX PRIVATE /W4 /permissive- /EHsc)
  if(BUILD_TESTING)
    target_compile_options(nsx_cpu_tests PRIVATE /W4 /permissive- /EHsc /UNDEBUG)
    target_compile_options(nsx_memory_tests PRIVATE /W4 /permissive- /EHsc /UNDEBUG)
    target_compile_options(nsx_mmu_tests PRIVATE /W4 /permissive- /EHsc /UNDEBUG)
    target_compile_options(nsx_paged_memory_tests PRIVATE /W4 /permissive- /EHsc /UNDEBUG)
    target_compile_options(nsx_memory_budget_tests PRIVATE /W4 /permissive- /EHsc /UNDEBUG)
    target_compile_options(nsx_machine_tests PRIVATE /W4 /permissive- /EHsc /UNDEBUG)
  endif()
  set_property(TARGET NSX PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
  set_property(TARGET nsx_cpu PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
  if(BUILD_TESTING)
    set_property(TARGET nsx_cpu_tests PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    set_property(TARGET nsx_memory_tests PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    set_property(TARGET nsx_mmu_tests PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    set_property(TARGET nsx_paged_memory_tests PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    set_property(TARGET nsx_memory_budget_tests PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    set_property(TARGET nsx_machine_tests PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
  endif()
endif()

if(BUILD_TESTING AND NOT MSVC)
  foreach(test_target
      nsx_cpu_tests
      nsx_memory_tests
      nsx_mmu_tests
      nsx_paged_memory_tests
      nsx_memory_budget_tests
      nsx_machine_tests)
    target_compile_options(${test_target} PRIVATE -UNDEBUG)
  endforeach()
endif()

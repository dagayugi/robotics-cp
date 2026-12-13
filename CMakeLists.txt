cmake_minimum_required(VERSION 3.20)
project(robotics_cp LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)

find_package(Eigen3 3.4 REQUIRED NO_MODULE)

add_library(pr_warnings INTERFACE)
target_compile_options(pr_warnings INTERFACE
  $<$<COMPILE_LANGUAGE:C>:-Wall -Wextra -Wpedantic -Wconversion>
  $<$<COMPILE_LANGUAGE:CXX>:-Wall -Wextra -Wpedantic -Wconversion>
)

if(ENABLE_SANITIZERS)
  target_compile_options(pr_warnings INTERFACE -fsanitize=address,undefined -fno-omit-frame-pointer)
  target_link_options(pr_warnings INTERFACE -fsanitize=address,undefined)
endif()

add_library(pr_core INTERFACE)
target_include_directories(pr_core INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(pr_core INTERFACE Eigen3::Eigen pr_warnings)

include(CTest)
if(BUILD_TESTING)
  add_executable(test_sanity tests/test_sanity.cpp)
  target_link_libraries(test_sanity PRIVATE pr_core)
  add_test(NAME sanity_check COMMAND test_sanity)
endif()

# Lesson modules
add_subdirectory(lessons/01_state_machine)

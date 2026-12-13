# Lesson 01: MissionPlanning / StateMachine

# --- C version ---
add_library(lesson01_robot_c_lib STATIC
  c/src/robot_c.c
)
target_include_directories(lesson01_robot_c_lib PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/c/include
)
target_link_libraries(lesson01_robot_c_lib PRIVATE pr_warnings)

# --- C++ version ---
add_library(lesson01_robot_cpp_lib STATIC
  cpp/src/robot_cpp.cpp
)
target_include_directories(lesson01_robot_cpp_lib PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/cpp/include
)
target_link_libraries(lesson01_robot_cpp_lib PUBLIC pr_core)

if(BUILD_TESTING)
  add_executable(test_robot_c c/tests/test_robot_c.c)
  target_link_libraries(test_robot_c PRIVATE lesson01_robot_c_lib pr_warnings)
  add_test(NAME lesson01_robot_c COMMAND test_robot_c)

  add_executable(test_robot_cpp cpp/tests/test_robot_cpp.cpp)
  target_link_libraries(test_robot_cpp PRIVATE lesson01_robot_cpp_lib pr_core)
  add_test(NAME lesson01_robot_cpp COMMAND test_robot_cpp)
endif()

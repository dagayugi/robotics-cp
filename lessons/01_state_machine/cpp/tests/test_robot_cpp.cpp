#include "pr_lesson01/robot_cpp.hpp"

#include <iostream>

namespace {

using pr::lesson01::Robot;
using pr::lesson01::RobotEvent;
using pr::lesson01::RobotState;

template <typename T>
bool expect_eq(const T& actual, const T& expected, const char* msg) {
  if (actual != expected) {
    std::cerr << "FAIL: " << msg << "\n";
    return false;
  }
  return true;
}

// Verify const member functions can be called through a const reference.
bool check_const_view(const Robot& robot) {
  return robot.battery() == 100 && robot.task_progress() == 0 &&
         robot.state() == RobotState::Patrolling && !robot.is_battery_low();
}

}  // namespace

int main() {
  // Note: No init() call needed — constructor initializes valid state automatically!
  Robot robot;

  if (!check_const_view(robot)) {
    std::cerr << "FAIL: initial state via const Robot&\n";
    return 1;
  }

  // 1. First detect_task: matches PythonRobotics robot_behavior_case.py
  if (!expect_eq(robot.process(RobotEvent::DetectTask), true, "1st detect_task")) return 1;
  if (!expect_eq(robot.state(), RobotState::Patrolling, "returns to patrolling")) return 1;
  if (!expect_eq(robot.battery(), 100, "recharged to 100%")) return 1;
  if (!expect_eq(robot.task_progress(), 30, "progress is 30% after 1st run")) return 1;

  // 2. Second detect_task: 30% -> 60%
  if (!expect_eq(robot.process(RobotEvent::DetectTask), true, "2nd detect_task")) return 1;
  if (!expect_eq(robot.task_progress(), 60, "progress is 60% after 2nd run")) return 1;

  // 3. Third & Fourth detect_task: reaches 100% and resets to 0%
  if (!expect_eq(robot.process(RobotEvent::DetectTask), true, "3rd detect_task")) return 1;
  if (!expect_eq(robot.task_progress(), 90, "progress is 90% after 3rd run")) return 1;

  if (!expect_eq(robot.process(RobotEvent::DetectTask), true, "4th detect_task")) return 1;
  if (!expect_eq(robot.state(), RobotState::Patrolling, "back to patrolling on complete")) return 1;
  if (!expect_eq(robot.battery(), 75, "1 step used 25% battery -> 75%")) return 1;
  if (!expect_eq(robot.task_progress(), 0, "reset_task sets progress to 0%")) return 1;

  // 4. Guard & invalid transition check
  if (!expect_eq(robot.process(RobotEvent::ReachBase), false, "invalid event rejected")) return 1;

  robot.force_state_for_test(RobotState::ExecutingTask, 80);
  if (!expect_eq(robot.process(RobotEvent::LowBattery), false, "guard blocks low_battery")) {
    return 1;
  }
  if (!expect_eq(robot.state(), RobotState::ExecutingTask, "state unchanged on guard fail")) {
    return 1;
  }

  std::cout << "PASS: test_robot_cpp\n";
  return 0;
}

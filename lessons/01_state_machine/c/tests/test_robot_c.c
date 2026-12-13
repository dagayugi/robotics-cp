#include "pr_lesson01/robot_c.h"

#include <stdio.h>

#define EXPECT_EQ_INT(actual, expected, msg)                                  \
  do {                                                                        \
    int a_ = (int)(actual);                                                   \
    int e_ = (int)(expected);                                                 \
    if (a_ != e_) {                                                           \
      fprintf(stderr, "FAIL: %s (actual=%d, expected=%d)\n", (msg), a_, e_); \
      return 1;                                                               \
    }                                                                         \
  } while (0)

int main(void) {
  /* Deliberately non-initial values so uninitialized reads never happen
   * and TODO 1 (robot_c_init) is strictly tested. */
  RobotC robot = {-1, -1, ROBOT_STATE_CHARGING};
  robot_c_init(&robot);

  /* 1. Initial state */
  EXPECT_EQ_INT(robot.state, ROBOT_STATE_PATROLLING, "initial state");
  EXPECT_EQ_INT(robot.battery, 100, "initial battery");
  EXPECT_EQ_INT(robot.task_progress, 0, "initial task_progress");
  EXPECT_EQ_INT(robot_c_is_battery_low(&robot), 0, "battery not low at 100%");

  /* 2. First detect_task: matches PythonRobotics robot_behavior_case.py */
  EXPECT_EQ_INT(robot_c_process(&robot, ROBOT_EVENT_DETECT_TASK), 1,
                "first detect_task succeeds");
  EXPECT_EQ_INT(robot.state, ROBOT_STATE_PATROLLING, "returns to patrolling");
  EXPECT_EQ_INT(robot.battery, 100, "recharged to 100%");
  EXPECT_EQ_INT(robot.task_progress, 30, "progress is 30% after 1st run");

  /* 3. Second detect_task: progress continues from 30% -> 60% */
  EXPECT_EQ_INT(robot_c_process(&robot, ROBOT_EVENT_DETECT_TASK), 1,
                "second detect_task succeeds");
  EXPECT_EQ_INT(robot.state, ROBOT_STATE_PATROLLING, "returns to patrolling (2nd)");
  EXPECT_EQ_INT(robot.battery, 100, "recharged to 100% (2nd)");
  EXPECT_EQ_INT(robot.task_progress, 60, "progress is 60% after 2nd run");

  /* 4. Third & Fourth detect_task: reaches 100% and resets to 0% */
  EXPECT_EQ_INT(robot_c_process(&robot, ROBOT_EVENT_DETECT_TASK), 1,
                "third detect_task succeeds");
  EXPECT_EQ_INT(robot.task_progress, 90, "progress is 90% after 3rd run");

  EXPECT_EQ_INT(robot_c_process(&robot, ROBOT_EVENT_DETECT_TASK), 1,
                "fourth detect_task completes task");
  EXPECT_EQ_INT(robot.state, ROBOT_STATE_PATROLLING, "back to patrolling on complete");
  EXPECT_EQ_INT(robot.battery, 75, "1 step used 25% battery -> 75%");
  EXPECT_EQ_INT(robot.task_progress, 0, "reset_task sets progress to 0%");

  /* 5. Guard & invalid transition check */
  EXPECT_EQ_INT(robot_c_process(&robot, ROBOT_EVENT_REACH_BASE), 0,
                "invalid event in patrolling returns false");

  robot.state = ROBOT_STATE_EXECUTING_TASK;
  robot.battery = 80;
  EXPECT_EQ_INT(robot_c_process(&robot, ROBOT_EVENT_LOW_BATTERY), 0,
                "low_battery blocked by guard when battery=80");
  EXPECT_EQ_INT(robot.state, ROBOT_STATE_EXECUTING_TASK,
                "state unchanged when guard blocks transition");

  printf("PASS: test_robot_c\n");
  return 0;
}

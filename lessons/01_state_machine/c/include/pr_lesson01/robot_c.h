#ifndef PR_LESSON01_ROBOT_C_H
#define PR_LESSON01_ROBOT_C_H

#include <stdbool.h>

typedef enum {
  ROBOT_STATE_PATROLLING = 0,
  ROBOT_STATE_EXECUTING_TASK,
  ROBOT_STATE_RETURNING_TO_BASE,
  ROBOT_STATE_CHARGING
} RobotState;

typedef enum {
  ROBOT_EVENT_DETECT_TASK = 0,
  ROBOT_EVENT_TASK_COMPLETE,
  ROBOT_EVENT_LOW_BATTERY,
  ROBOT_EVENT_REACH_BASE,
  ROBOT_EVENT_CHARGE_COMPLETE
} RobotEvent;

typedef struct {
  int battery;
  int task_progress;
  RobotState state;
} RobotC;

/* Initialize robot: battery=100, task_progress=0, state=PATROLLING */
void robot_c_init(RobotC* robot);

/* Guard: returns true when battery < 30 */
bool robot_c_is_battery_low(const RobotC* robot);

/* Action: reset task_progress to 0 */
void robot_c_reset_task(RobotC* robot);

/* Process one event according to PythonRobotics robot_behavior_case.py.
 * Returns true if the transition succeeded, false if invalid or blocked by guard.
 */
bool robot_c_process(RobotC* robot, RobotEvent event);

#endif /* PR_LESSON01_ROBOT_C_H */

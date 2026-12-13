#include "pr_lesson01/robot_c.h"

#include <stddef.h>

static void on_enter_executing_task(RobotC* robot) {
  while (robot->state == ROBOT_STATE_EXECUTING_TASK) {
    robot->task_progress += 10;
    robot->battery -= 25;

    if (robot->task_progress >= 100) {
      robot_c_process(robot, ROBOT_EVENT_TASK_COMPLETE);
      break;
    } else if (robot_c_is_battery_low(robot)) {
      robot_c_process(robot, ROBOT_EVENT_LOW_BATTERY);
      break;
    }
  }
}

static void on_enter_returning_to_base(RobotC* robot) {
  robot_c_process(robot, ROBOT_EVENT_REACH_BASE);
}

static void on_enter_charging(RobotC* robot) {
  robot->battery = 100;
  robot_c_process(robot, ROBOT_EVENT_CHARGE_COMPLETE);
}

void robot_c_init(RobotC* robot) {
  /* TODO 1: NULLチェックのあと、battery=100, task_progress=0,
   * state=ROBOT_STATE_PATROLLING を設定してください。
   * ヒント: ポインタ越しにメンバへアクセスするときは -> を使います。
   */
  if (robot == NULL) {
    return;
  }
  robot->battery = 100;
  robot->task_progress = 0;
  robot->state = ROBOT_STATE_PATROLLING;
}

bool robot_c_is_battery_low(const RobotC* robot) {
  /* TODO 2: robot が NULL でなく、battery < 30 のとき true を返してください。 */
  if (robot == NULL){
    return false;
  }
  if (robot->battery < 30) {
    return true;
  }
  return false;
}

void robot_c_reset_task(RobotC* robot) {
  /* TODO 3: task_progress を 0 にリセットしてください。 */
  if (robot == NULL) {
    return;
  }
  robot->task_progress = 0;
}

bool robot_c_process(RobotC* robot, RobotEvent event) {
  /* TODO 4: 現在の状態 robot->state と event の組み合わせに応じて遷移を実装してください。
   *
   * 遷移ルール（Python 本家 robot_behavior_case.py と同一）:
   *  1) PATROLLING        + DETECT_TASK     -> EXECUTING_TASK    (入場後: on_enter_executing_task)
   *  2) EXECUTING_TASK    + TASK_COMPLETE   -> PATROLLING        (アクション: robot_c_reset_task)
   *  3) EXECUTING_TASK    + LOW_BATTERY     -> RETURNING_TO_BASE (ガード: robot_c_is_battery_low,
   *                                                               入場後: on_enter_returning_to_base)
   *  4) RETURNING_TO_BASE + REACH_BASE      -> CHARGING          (入場後: on_enter_charging)
   *  5) CHARGING          + CHARGE_COMPLETE -> PATROLLING
   *
   * それ以外の組み合わせ、またはガードが false のときは状態を変えず false を返します。
   */
  
  if (robot == NULL) {
    return false;
  }

  switch (robot->state) {
    case ROBOT_STATE_PATROLLING:
      if (event == ROBOT_EVENT_DETECT_TASK) {
        robot->state = ROBOT_STATE_EXECUTING_TASK;
        on_enter_executing_task(robot);
        return true;
      }
      break;

    case ROBOT_STATE_EXECUTING_TASK:
      if (event == ROBOT_EVENT_TASK_COMPLETE) {
        robot_c_reset_task(robot);
        robot->state = ROBOT_STATE_PATROLLING;
        return true;
      } else if (event == ROBOT_EVENT_LOW_BATTERY) {
        if (!robot_c_is_battery_low(robot)) {
          return false;
        }
        robot->state = ROBOT_STATE_RETURNING_TO_BASE;
        on_enter_returning_to_base(robot);
        return true;
      }
      break;

    case ROBOT_STATE_RETURNING_TO_BASE:
      if (event == ROBOT_EVENT_REACH_BASE) {
        robot->state = ROBOT_STATE_CHARGING;
        on_enter_charging(robot);
        return true;
      }
      break;

    case ROBOT_STATE_CHARGING:
      if (event == ROBOT_EVENT_CHARGE_COMPLETE) {
        robot->state = ROBOT_STATE_PATROLLING;
        return true;
      }
      break;
    
    default:
      break;
  
  }
  
  return false;
}

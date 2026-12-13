#include "pr_lesson01/robot_cpp.hpp"

namespace pr::lesson01 {

void Robot::on_enter_executing_task() {
  while (state_ == RobotState::ExecutingTask) {
    task_progress_ += 10;
    battery_ -= 25;

    if (task_progress_ >= 100) {
      process(RobotEvent::TaskComplete);
      break;
    } else if (is_battery_low()) {
      process(RobotEvent::LowBattery);
      break;
    }
  }
}

void Robot::on_enter_returning_to_base() {
  process(RobotEvent::ReachBase);
}

void Robot::on_enter_charging() {
  battery_ = 100;
  process(RobotEvent::ChargeComplete);
}

bool Robot::is_battery_low() const noexcept {
  // TODO 1: battery_ < 30 なら true、それ以外は false を返してください。
  // 注目: C 版と違って NULL チェックが不要な理由を意識してみましょう！
  if (battery_ < 30) {
    return true;
  }
  return false;
}

void Robot::reset_task() noexcept {
  // TODO 2: task_progress_ を 0 にリセットしてください。
  task_progress_ = 0;
}

bool Robot::process(RobotEvent event) {
  // TODO 3: state_ と event の組み合わせに応じて状態遷移を実装してください。
  // C 版 (c/src/robot_c.c) と全く同じ 5 つの遷移ルールです。
  // ヒント: enum class は RobotState::Patrolling, RobotEvent::DetectTask のように書きます。
  
  switch (state_) {
    case RobotState::Patrolling:
      if (event == RobotEvent::DetectTask) {
        state_ = RobotState::ExecutingTask;
        on_enter_executing_task();
        return true;
      }
      break;

    case RobotState::ExecutingTask:
      if (event == RobotEvent::TaskComplete) {
        reset_task();
        state_ = RobotState::Patrolling;
        return true;
      } else if (event == RobotEvent::LowBattery) {
        if (!is_battery_low()) {
          return false;
        }

        state_ = RobotState::ReturningToBase;
        on_enter_returning_to_base();
        return true;
      }
      break;
    
    case RobotState::ReturningToBase:
      if (event == RobotEvent::ReachBase) {
        state_ = RobotState::Charging;
        on_enter_charging();
        return true;
      }
      break;

    case RobotState::Charging:
      if (event == RobotEvent::ChargeComplete) {
        state_ = RobotState::Patrolling;
        return true;
      }
      break;

    default:
      break;
  }

  return false;
}

}  // namespace pr::lesson01

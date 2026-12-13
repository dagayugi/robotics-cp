#pragma once

namespace pr::lesson01 {

enum class RobotState {
  Patrolling,
  ExecutingTask,
  ReturningToBase,
  Charging,
};

enum class RobotEvent {
  DetectTask,
  TaskComplete,
  LowBattery,
  ReachBase,
  ChargeComplete,
};

class Robot {
 public:
  Robot() = default;

  // Read-only getters (const member functions: guaranteed not to mutate state)
  [[nodiscard]] int battery() const noexcept { return battery_; }
  [[nodiscard]] int task_progress() const noexcept { return task_progress_; }
  [[nodiscard]] RobotState state() const noexcept { return state_; }

  // Guard: returns true when battery_ < 30
  [[nodiscard]] bool is_battery_low() const noexcept;

  // Action: reset task_progress_ to 0
  void reset_task() noexcept;

  // Process one event. Returns true on transition, false if invalid or blocked by guard.
  bool process(RobotEvent event);

  // Helper for testing guard-block scenarios without exposing raw mutable fields.
  void force_state_for_test(RobotState state, int battery) noexcept {
    state_ = state;
    battery_ = battery;
  }

 private:
  void on_enter_executing_task();
  void on_enter_returning_to_base();
  void on_enter_charging();

  int battery_{100};
  int task_progress_{0};
  RobotState state_{RobotState::Patrolling};
};

}  // namespace pr::lesson01

#pragma once

#include <cmath>
#include <numbers>

namespace pr {

/// Normalize angle in radians into [-pi, pi).
[[nodiscard]] inline double normalize_angle(double angle_rad) noexcept {
  constexpr double kPi = std::numbers::pi;
  constexpr double kTwoPi = 2.0 * kPi;
  double wrapped = std::fmod(angle_rad + kPi, kTwoPi);
  if (wrapped < 0.0) {
    wrapped += kTwoPi;
  }
  return wrapped - kPi;
}

}  // namespace pr

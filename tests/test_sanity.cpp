#include <Eigen/Dense>
#include <cmath>
#include <iostream>
#include <numbers>

#include "pr_cpp/angle.hpp"

namespace {

bool approx_equal(double a, double b, double tol = 1e-12) {
  return std::abs(a - b) <= tol;
}

}  // namespace

int main() {
  constexpr double kPi = std::numbers::pi;

  // 1. Angle normalization check: [-pi, pi)
  if (!approx_equal(pr::normalize_angle(0.0), 0.0)) {
    std::cerr << "FAIL: normalize_angle(0.0)\n";
    return 1;
  }
  if (!approx_equal(pr::normalize_angle(3.0 * kPi / 2.0), -kPi / 2.0)) {
    std::cerr << "FAIL: normalize_angle(3*pi/2)\n";
    return 1;
  }
  if (!approx_equal(pr::normalize_angle(-3.0 * kPi / 2.0), kPi / 2.0)) {
    std::cerr << "FAIL: normalize_angle(-3*pi/2)\n";
    return 1;
  }

  // 2. Eigen fixed-size matrix check (stack-allocated, no heap allocation)
  const Eigen::Matrix2d rot = Eigen::Rotation2Dd(kPi / 2.0).toRotationMatrix();
  const Eigen::Vector2d v(1.0, 0.0);
  const Eigen::Vector2d v_rot = rot * v;
  if (!approx_equal(v_rot.x(), 0.0) || !approx_equal(v_rot.y(), 1.0)) {
    std::cerr << "FAIL: Eigen 2D rotation\n";
    return 1;
  }

  std::cout << "PASS: pr_cpp sanity check (C++20 + Eigen "
            << EIGEN_WORLD_VERSION << "." << EIGEN_MAJOR_VERSION << "."
            << EIGEN_MINOR_VERSION << ")\n";
  return 0;
}

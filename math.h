#pragma once

#include <concepts>
#include <limits>
#include <numbers>
#include <random>

// Constants
template <std::floating_point T> const T pi = std::numbers::pi_v<T>;
template <std::floating_point T> const T infinity = std::numeric_limits<T>::infinity();

// Utility functions

/// Convert degrees to radians
template <std::floating_point T> inline T radians(T v) { return v * pi<T> / 180.0; }

/// Convert radians to degrees
template <std::floating_point T> inline T degrees(T v) { return v * 180.0 / pi<T>; }

/// Constrain a value to lie between two values (x , y) using a percentage (a)
template <std::floating_point T> inline T mix(T x, T y, T a) { return (1.0 - a) * x + a * y; }

/// Returns a random real in [0, 1)
template <std::floating_point T> inline T random() {
  static std::uniform_real_distribution<T> distribution(0.0, 1.0);
  static std::mt19937 generator;
  return distribution(generator);
}

/// Returns a random real in [min, max)
template <std::floating_point T> inline T random(T min, T max) { return min + (max - min) * random<T>(); }
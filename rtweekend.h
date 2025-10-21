#pragma once

#include <cmath>
#include <concepts>
#include <fstream>
#include <iostream>
#include <limits>
#include <memory>
#include <numbers>

// Constants
template <std::floating_point T> const T pi = std::numbers::pi_v<T>;
template <std::floating_point T> const T infinity = std::numeric_limits<T>::infinity();

// Utility functions

/// Convert degrees to radians
template <std::floating_point T> inline T deg2rad(T v) { return v * pi<T> / 180.0; }

/// Convert radians to degrees
template <std::floating_point T> inline T rad2deg(T v) { return v * 180.0 / pi<T>; }

/// Constrain a value to lie between two values (x , y) using a percentage (a)

template <std::floating_point T> inline T mix(T x, T y, T a) { return (1.0 - a) * x + a * y; }
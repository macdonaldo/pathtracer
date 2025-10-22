#pragma once

#include "math.h"

template <std::floating_point T> class interval {
public:
  T min, max;

  interval() : min(+infinity), max(-infinity) {} // Default interval is empty

  interval(T min, T max) : min(min), max(max) {}

  T size() const { return max - min; }

  bool contains(T x) const { return min <= x && x <= max; }

  bool surrounds(T x) const { return min < x && x < max; }

  static const interval empty, universe;
};

const interval interval::empty = interval(+infinity, -infinity);
const interval interval::universe = interval(-infinity, +infinity);
#pragma once

#include "math.h"

template <std::floating_point T> class interval {
public:
  T min, max;

  interval() : min(+infinity<T>), max(-infinity<T>) {} // Default interval is empty

  interval(T min, T max) : min(min), max(max) {}

  T size() const { return max - min; }

  bool contains(T x) const { return min <= x && x <= max; }

  bool surrounds(T x) const { return min < x && x < max; }

  T clamp(T x) const {
    if (x < min)
      return min;
    if (x > max)
      return max;
    return x;
  }

  static const interval empty, universe;
};

template <std::floating_point T> const interval<T> interval<T>::empty = interval(+infinity<T>, -infinity<T>);
template <std::floating_point T> const interval<T> interval<T>::universe = interval(-infinity<T>, +infinity<T>);
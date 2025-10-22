#pragma once

#include <concepts>

#include "math.h"
#include "ray.h"

template <std::floating_point T> class camera {
public:
  camera(T aspect_ratio, T vfov)
      : focal_length(1.0), t(-focal_length * std::tan(vfov * 0.5)), b(-t), r(t * aspect_ratio), l(-r) {}

  ray getRay(T p, T q) {
    point3 P(mix(l, r, p), mix(b, t, q), -focal_length);
    point3 O(0.0);
    vec3 D = P - O;
    return ray(O, D.normalize());
  }

private:
  T focal_length;
  // Image plane/view port corners - top, bottom, left, right
  T t, b, r, l;
};

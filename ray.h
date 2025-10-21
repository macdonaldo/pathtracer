#pragma once

#include "vec.h"

class ray {
public:
  ray() {}
  ray(const point3 &origin, const vec3 &direction) : o(origin), d(direction) {}

  const point3 &origin() const { return o; }
  const vec3 &direction() const { return d; }

  template <std::floating_point T> point3 at(T t) const { return o + (t * d); }

private:
  point3 o;
  vec3 d;
};
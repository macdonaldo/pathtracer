#pragma once

#include "interval.h"
#include "ray.h"
#include "vec.h"

#include <concepts>

template <std::floating_point T> class hit_record {
public:
  point3 p;
  vec3 normal;
  T t;
  bool front_face;

  /**
   * Set the hit record normal vector.
   * NOTE: The parameter outword_normal is assumed to have unit length.
   */
  void set_face_normal(const ray &r, const vec3 &outward_normal) {
    front_face = dot(r.direction(), outward_normal) < 0.0;
    // normal will point opposite to the direction of the incident ray
    normal = front_face ? outward_normal : -outward_normal;
  }
};

template <std::floating_point T> class hittable {
public:
  virtual ~hittable() = default;

  virtual bool hit(const ray &r, interval<T> ray_t, hit_record<T> &rec) const = 0;
};
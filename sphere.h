#pragma once

#include "hittable.h"

template <std::floating_point T> class sphere : public hittable<T> {
public:
  sphere(const point3 &center, T radius) : center(center), radius(std::fmax(0, radius)) {}

  bool hit(const ray &r, T ray_tmin, T ray_tmax, hit_record<T> &rec) const override {
    auto oc = center - r.origin();
    auto a = dot(r.direction(), r.direction());
    auto h = dot(r.direction(), oc);
    auto c = dot(oc, oc) - radius * radius;
    auto discriminant = h * h - a * c;
    if (discriminant < 0) {
      return false;
    }
    auto sqrtd = std::sqrt(discriminant);

    // Find the nearest root that lies within the acceptable range
    auto root = (h - sqrtd) / a;
    if (root <= ray_tmin || ray_tmax <= root) {
      root = (h + sqrtd) / a;
      if (root <= ray_tmin || ray_tmax <= root)
        return false;
    }

    rec.t = root;
    rec.p = r.at(rec.t);
    vec3 outward_normal = (rec.p - center) / radius;
    rec.set_face_normal(r, outward_normal);

    return true;
  }

private:
  point3 center;
  T radius;
};
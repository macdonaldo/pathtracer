#pragma once

#include "hittable.h"

#include <vector>

template <std::floating_point T> class hittable_list : public hittable<T> {
public:
  std::vector<std::shared_ptr<hittable<T>>> objects;

  hittable_list() {}
  hittable_list(std::shared_ptr<hittable<T>> object) { add(object); }

  void clear() { objects.clear(); }

  void add(std::shared_ptr<hittable<T>> object) { objects.push_back(object); }

  bool hit(const ray &r, T ray_tmin, T ray_tmax, hit_record<T> &rec) const override {
    hit_record<T> temp_rec;
    bool hit_anything = false;
    auto closest_so_far = ray_tmax;

    for (const auto &object : objects) {
      if (object->hit(r, ray_tmin, closest_so_far, temp_rec)) {
        hit_anything = true;
        closest_so_far = temp_rec.t;
        rec = temp_rec;
      }
    }
    return hit_anything;
  }
};
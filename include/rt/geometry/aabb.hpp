#pragma once

#include "rt/core/ray.hpp"
#include "rt/core/vec3.hpp"

namespace rt {

class AABB {
 public:
  AABB() = default;
  AABB(const Point3& min_pt, const Point3& max_pt)
      : min_(min_pt), max_(max_pt) {}

  const Point3& min() const { return min_; }
  const Point3& max() const { return max_; }

  bool hit(const Ray& r, double t_min, double t_max) const;

  static AABB surrounding_box(const AABB& box0, const AABB& box1);

 private:
  Point3 min_;
  Point3 max_;
};

}  // namespace rt
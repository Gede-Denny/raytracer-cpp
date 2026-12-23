#include "rt/geometry/aabb.hpp"

#include <algorithm>
#include <cmath>

namespace rt {

bool AABB::hit(const Ray& r, double t_min, double t_max) const {
  for (int axis = 0; axis < 3; ++axis) {
    double inv_d = 1.0 / r.direction()[axis];
    double t0 = (min_[axis] - r.origin()[axis]) * inv_d;
    double t1 = (max_[axis] - r.origin()[axis]) * inv_d;
    if (inv_d < 0.0) std::swap(t0, t1);

    t_min = t0 > t_min ? t0 : t_min;
    t_max = t1 < t_max ? t1 : t_max;
    if (t_max <= t_min) return false;
  }
  return true;
}

AABB AABB::surrounding_box(const AABB& box0, const AABB& box1) {
  Point3 small(std::fmin(box0.min().x, box1.min().x),
               std::fmin(box0.min().y, box1.min().y),
               std::fmin(box0.min().z, box1.min().z));
  Point3 big(std::fmax(box0.max().x, box1.max().x),
             std::fmax(box0.max().y, box1.max().y),
             std::fmax(box0.max().z, box1.max().z));
  return AABB(small, big);
}

}  // namespace rt
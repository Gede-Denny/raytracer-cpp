#pragma once

#include "rt/core/vec3.hpp"

namespace rt {

class Ray {
 public:
  Ray() = default;
  Ray(const Point3& origin, const Vec3& direction)
      : origin_(origin), dir_(direction) {}

  const Point3& origin() const { return origin_; }
  const Vec3& direction() const { return dir_; }

  Point3 at(double t) const { return origin_ + t * dir_; }

 private:
  Point3 origin_;
  Vec3 dir_;
};

}  // namespace rt
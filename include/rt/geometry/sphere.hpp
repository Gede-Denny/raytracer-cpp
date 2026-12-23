#pragma once

#include <memory>

#include "rt/geometry/hittable.hpp"

namespace rt {

class Sphere : public Hittable {
 public:
  Sphere(Point3 center, double radius, std::shared_ptr<Material> mat);

  bool hit(const Ray& r, double t_min, double t_max,
           HitRecord& rec) const override;
  bool bounding_box(AABB& output_box) const override;

 private:
  Point3 center_;
  double radius_;
  std::shared_ptr<Material> mat_;
};

}  // namespace rt
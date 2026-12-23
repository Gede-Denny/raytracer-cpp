#pragma once

#include <memory>

#include "rt/geometry/hittable.hpp"

namespace rt {

class Triangle : public Hittable {
 public:
  Triangle(Point3 v0, Point3 v1, Point3 v2, std::shared_ptr<Material> mat);

  bool hit(const Ray& r, double t_min, double t_max,
           HitRecord& rec) const override;
  bool bounding_box(AABB& output_box) const override;

 private:
  Point3 v0_, v1_, v2_;
  Vec3 normal_;
  std::shared_ptr<Material> mat_;
};

}  // namespace rt
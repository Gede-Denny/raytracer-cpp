#pragma once

#include <memory>
#include <vector>

#include "rt/geometry/hittable.hpp"

namespace rt {

class BVHNode : public Hittable {
 public:
  BVHNode(std::vector<std::shared_ptr<Hittable>>& objects, size_t start,
          size_t end);

  bool hit(const Ray& r, double t_min, double t_max,
           HitRecord& rec) const override;
  bool bounding_box(AABB& output_box) const override;

 private:
  std::shared_ptr<Hittable> left_;
  std::shared_ptr<Hittable> right_;
  AABB box_;
};

}  // namespace rt
#pragma once

#include <memory>
#include <vector>

#include "rt/geometry/bvh.hpp"
#include "rt/geometry/hittable.hpp"

namespace rt {

class Scene {
 public:
  void add(std::shared_ptr<Hittable> object);
  void build_bvh();
  bool hit(const Ray& r, double t_min, double t_max, HitRecord& rec) const;

  void set_background(const Color& top, const Color& bottom);
  Color background_color(const Ray& r) const;

 private:
  std::vector<std::shared_ptr<Hittable>> objects_;
  std::shared_ptr<BVHNode> bvh_root_;
  Color bg_top_{0.5, 0.7, 1.0};
  Color bg_bottom_{1.0, 1.0, 1.0};
};

}  // namespace rt
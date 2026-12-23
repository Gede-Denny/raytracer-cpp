#include "rt/core/scene.hpp"

namespace rt {

void Scene::add(std::shared_ptr<Hittable> object) {
  objects_.push_back(std::move(object));
}

void Scene::build_bvh() {
  if (!objects_.empty()) {
    bvh_root_ = std::make_shared<BVHNode>(objects_, 0, objects_.size());
  }
}

bool Scene::hit(const Ray& r, double t_min, double t_max,
                HitRecord& rec) const {
  if (bvh_root_) {
    return bvh_root_->hit(r, t_min, t_max, rec);
  }
  return false;
}

void Scene::set_background(const Color& top, const Color& bottom) {
  bg_top_ = top;
  bg_bottom_ = bottom;
}

Color Scene::background_color(const Ray& r) const {
  Vec3 unit_dir = unit_vector(r.direction());
  double a = 0.5 * (unit_dir.y + 1.0);
  return (1.0 - a) * bg_bottom_ + a * bg_top_;
}

}  // namespace rt
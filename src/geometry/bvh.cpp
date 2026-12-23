#include "rt/geometry/bvh.hpp"

#include <algorithm>

#include "rt/utils/random.hpp"

namespace rt {

namespace {

bool box_compare(const std::shared_ptr<Hittable>& a,
                 const std::shared_ptr<Hittable>& b, int axis) {
  AABB box_a, box_b;
  a->bounding_box(box_a);
  b->bounding_box(box_b);
  return box_a.min()[axis] < box_b.min()[axis];
}

}  // namespace

BVHNode::BVHNode(std::vector<std::shared_ptr<Hittable>>& objects, size_t start,
                 size_t end) {
  int axis = random_int(0, 2);
  auto comparator = [axis](const auto& a, const auto& b) {
    return box_compare(a, b, axis);
  };

  size_t span = end - start;
  if (span == 1) {
    left_ = right_ = objects[start];
  } else if (span == 2) {
    if (comparator(objects[start], objects[start + 1])) {
      left_ = objects[start];
      right_ = objects[start + 1];
    } else {
      left_ = objects[start + 1];
      right_ = objects[start];
    }
  } else {
    std::sort(objects.begin() + static_cast<ptrdiff_t>(start),
              objects.begin() + static_cast<ptrdiff_t>(end), comparator);
    size_t mid = start + span / 2;
    left_ = std::make_shared<BVHNode>(objects, start, mid);
    right_ = std::make_shared<BVHNode>(objects, mid, end);
  }

  AABB box_left, box_right;
  left_->bounding_box(box_left);
  right_->bounding_box(box_right);
  box_ = AABB::surrounding_box(box_left, box_right);
}

bool BVHNode::hit(const Ray& r, double t_min, double t_max,
                  HitRecord& rec) const {
  if (!box_.hit(r, t_min, t_max)) return false;

  bool hit_left = left_->hit(r, t_min, t_max, rec);
  bool hit_right = right_->hit(r, t_min, hit_left ? rec.t : t_max, rec);
  return hit_left || hit_right;
}

bool BVHNode::bounding_box(AABB& output_box) const {
  output_box = box_;
  return true;
}

}  // namespace rt
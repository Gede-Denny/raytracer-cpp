#include "rt/geometry/triangle.hpp"

#include <cmath>

namespace rt {

Triangle::Triangle(Point3 v0, Point3 v1, Point3 v2,
                   std::shared_ptr<Material> mat)
    : v0_(v0), v1_(v1), v2_(v2), mat_(std::move(mat)) {
  normal_ = unit_vector(cross(v1_ - v0_, v2_ - v0_));
}

// Algoritma Moller-Trumbore untuk perpotongan sinar dan segitiga
bool Triangle::hit(const Ray& r, double t_min, double t_max,
                   HitRecord& rec) const {
  constexpr double eps = 1e-8;
  Vec3 edge1 = v1_ - v0_;
  Vec3 edge2 = v2_ - v0_;
  Vec3 h = cross(r.direction(), edge2);
  double a = dot(edge1, h);

  if (std::fabs(a) < eps) return false;

  double f = 1.0 / a;
  Vec3 s = r.origin() - v0_;
  double u = f * dot(s, h);
  if (u < 0.0 || u > 1.0) return false;

  Vec3 q = cross(s, edge1);
  double v = f * dot(r.direction(), q);
  if (v < 0.0 || u + v > 1.0) return false;

  double t = f * dot(edge2, q);
  if (t < t_min || t > t_max) return false;

  rec.t = t;
  rec.p = r.at(t);
  rec.set_face_normal(r, normal_);
  rec.mat = mat_;
  return true;
}

bool Triangle::bounding_box(AABB& output_box) const {
  constexpr double pad = 1e-4;
  Point3 min_pt(std::fmin(v0_.x, std::fmin(v1_.x, v2_.x)) - pad,
                std::fmin(v0_.y, std::fmin(v1_.y, v2_.y)) - pad,
                std::fmin(v0_.z, std::fmin(v1_.z, v2_.z)) - pad);
  Point3 max_pt(std::fmax(v0_.x, std::fmax(v1_.x, v2_.x)) + pad,
                std::fmax(v0_.y, std::fmax(v1_.y, v2_.y)) + pad,
                std::fmax(v0_.z, std::fmax(v1_.z, v2_.z)) + pad);
  output_box = AABB(min_pt, max_pt);
  return true;
}

}  // namespace rt
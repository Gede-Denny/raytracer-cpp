#include "rt/geometry/sphere.hpp"

#include <cmath>

namespace rt {

Sphere::Sphere(Point3 center, double radius, std::shared_ptr<Material> mat)
    : center_(center), radius_(radius), mat_(std::move(mat)) {}

bool Sphere::hit(const Ray& r, double t_min, double t_max,
                 HitRecord& rec) const {
  Vec3 oc = r.origin() - center_;
  double a = r.direction().length_squared();
  double half_b = dot(oc, r.direction());
  double c = oc.length_squared() - radius_ * radius_;

  double discriminant = half_b * half_b - a * c;
  if (discriminant < 0.0) return false;

  double sqrtd = std::sqrt(discriminant);
  double root = (-half_b - sqrtd) / a;
  if (root < t_min || root > t_max) {
    root = (-half_b + sqrtd) / a;
    if (root < t_min || root > t_max) return false;
  }

  rec.t = root;
  rec.p = r.at(rec.t);
  Vec3 outward_normal = (rec.p - center_) / radius_;
  rec.set_face_normal(r, outward_normal);
  rec.mat = mat_;
  return true;
}

bool Sphere::bounding_box(AABB& output_box) const {
  double r = std::fabs(radius_);
  Vec3 rv(r, r, r);
  output_box = AABB(center_ - rv, center_ + rv);
  return true;
}

}  // namespace rt
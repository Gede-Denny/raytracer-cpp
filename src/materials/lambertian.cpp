#include "rt/materials/lambertian.hpp"

#include "rt/utils/random.hpp"

namespace rt {

Lambertian::Lambertian(const Color& albedo) : albedo_(albedo) {}

bool Lambertian::scatter(const Ray&, const HitRecord& rec, Color& attenuation,
                         Ray& scattered) const {
  Vec3 scatter_dir = rec.normal + random_unit_vector();
  if (scatter_dir.near_zero()) scatter_dir = rec.normal;

  scattered = Ray(rec.p, scatter_dir);
  attenuation = albedo_;
  return true;
}

}  // namespace rt
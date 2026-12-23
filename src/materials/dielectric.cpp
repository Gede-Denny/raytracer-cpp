#include "rt/materials/dielectric.hpp"

#include <cmath>

#include "rt/utils/random.hpp"

namespace rt {

Dielectric::Dielectric(double index_of_refraction) : ir_(index_of_refraction) {}

bool Dielectric::scatter(const Ray& r_in, const HitRecord& rec,
                         Color& attenuation, Ray& scattered) const {
  attenuation = Color(1.0, 1.0, 1.0);
  double refraction_ratio = rec.front_face ? (1.0 / ir_) : ir_;

  Vec3 unit_dir = unit_vector(r_in.direction());
  double cos_theta = std::fmin(dot(-unit_dir, rec.normal), 1.0);
  double sin_theta = std::sqrt(1.0 - cos_theta * cos_theta);

  bool cannot_refract = refraction_ratio * sin_theta > 1.0;
  Vec3 direction;

  if (cannot_refract ||
      reflectance(cos_theta, refraction_ratio) > random_double()) {
    direction = reflect(unit_dir, rec.normal);
  } else {
    direction = refract(unit_dir, rec.normal, refraction_ratio);
  }

  scattered = Ray(rec.p, direction);
  return true;
}

double Dielectric::reflectance(double cosine, double ref_idx) {
  // Aproksimasi Schlick untuk efek refleksi Fresnel
  double r0 = (1.0 - ref_idx) / (1.0 + ref_idx);
  r0 = r0 * r0;
  return r0 + (1.0 - r0) * std::pow((1.0 - cosine), 5.0);
}

}  // namespace rt
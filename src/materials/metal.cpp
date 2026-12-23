#include "rt/materials/metal.hpp"

#include <algorithm>

#include "rt/utils/random.hpp"

namespace rt {

Metal::Metal(const Color& albedo, double fuzz)
    : albedo_(albedo), fuzz_(std::clamp(fuzz, 0.0, 1.0)) {}

bool Metal::scatter(const Ray& r_in, const HitRecord& rec, Color& attenuation,
                    Ray& scattered) const {
  Vec3 reflected = reflect(unit_vector(r_in.direction()), rec.normal);
  scattered = Ray(rec.p, reflected + fuzz_ * random_in_unit_sphere());
  attenuation = albedo_;
  return dot(scattered.direction(), rec.normal) > 0.0;
}

}  // namespace rt
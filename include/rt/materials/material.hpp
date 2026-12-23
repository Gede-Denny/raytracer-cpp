#pragma once

#include "rt/core/ray.hpp"
#include "rt/geometry/hittable.hpp"

namespace rt {

class Material {
 public:
  virtual ~Material() = default;

  virtual bool scatter(const Ray& r_in, const HitRecord& rec,
                       Color& attenuation, Ray& scattered) const = 0;

  virtual Color emitted() const { return {0.0, 0.0, 0.0}; }
};

}  // namespace rt
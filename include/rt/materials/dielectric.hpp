#pragma once

#include "rt/materials/material.hpp"

namespace rt {

class Dielectric : public Material {
 public:
  explicit Dielectric(double index_of_refraction);

  bool scatter(const Ray& r_in, const HitRecord& rec, Color& attenuation,
               Ray& scattered) const override;

 private:
  double ir_;
  static double reflectance(double cosine, double ref_idx);
};

}  // namespace rt
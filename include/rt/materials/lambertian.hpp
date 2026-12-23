#pragma once

#include "rt/materials/material.hpp"

namespace rt {

class Lambertian : public Material {
 public:
  explicit Lambertian(const Color& albedo);

  bool scatter(const Ray& r_in, const HitRecord& rec, Color& attenuation,
               Ray& scattered) const override;

 private:
  Color albedo_;
};

}  // namespace rt
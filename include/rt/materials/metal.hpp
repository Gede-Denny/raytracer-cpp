#pragma once

#include "rt/materials/material.hpp"

namespace rt {

class Metal : public Material {
 public:
  Metal(const Color& albedo, double fuzz);

  bool scatter(const Ray& r_in, const HitRecord& rec, Color& attenuation,
               Ray& scattered) const override;

 private:
  Color albedo_;
  double fuzz_;
};

}  // namespace rt
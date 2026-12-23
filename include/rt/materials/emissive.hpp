#pragma once

#include "rt/materials/material.hpp"

namespace rt {

class Emissive : public Material {
 public:
  explicit Emissive(const Color& emit_color) : emit_(emit_color) {}

  bool scatter(const Ray&, const HitRecord&, Color&, Ray&) const override {
    return false;
  }

  Color emitted() const override { return emit_; }

 private:
  Color emit_;
};

}  // namespace rt
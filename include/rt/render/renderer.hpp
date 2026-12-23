#pragma once

#include <cstdint>
#include <vector>

#include "rt/core/camera.hpp"
#include "rt/core/scene.hpp"
#include "rt/utils/cli.hpp"

namespace rt {

class Renderer {
 public:
  std::vector<uint8_t> render(const Scene& scene, const Camera& camera,
                              const RenderConfig& config) const;

 private:
  Color trace_ray(const Ray& r, const Scene& scene, int depth) const;
};

}  // namespace rt
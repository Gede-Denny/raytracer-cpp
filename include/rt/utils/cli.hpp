#pragma once

#include <string>

namespace rt {

struct RenderConfig {
  int width = 960;
  int height = 540;
  int samples_per_pixel = 100;
  int max_depth = 30;
  int threads = 0;  // 0 berarti otomatis memakai semua core CPU
  std::string output_path = "output/render.png";
};

RenderConfig parse_cli(int argc, char* argv[]);

}  // namespace rt
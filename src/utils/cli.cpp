#include "rt/utils/cli.hpp"

#include <cstdlib>
#include <iostream>
#include <string>

namespace rt {

RenderConfig parse_cli(int argc, char* argv[]) {
  RenderConfig config;

  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == "--width" && i + 1 < argc) {
      config.width = std::stoi(argv[++i]);
    } else if (arg == "--height" && i + 1 < argc) {
      config.height = std::stoi(argv[++i]);
    } else if (arg == "--samples" && i + 1 < argc) {
      config.samples_per_pixel = std::stoi(argv[++i]);
    } else if (arg == "--depth" && i + 1 < argc) {
      config.max_depth = std::stoi(argv[++i]);
    } else if (arg == "--threads" && i + 1 < argc) {
      config.threads = std::stoi(argv[++i]);
    } else if (arg == "--output" && i + 1 < argc) {
      config.output_path = argv[++i];
    } else if (arg == "--help" || arg == "-h") {
      std::cout << "Penggunaan: raytracer [opsi]\n"
                << "  --width <px>     Lebar gambar (default: 960)\n"
                << "  --height <px>    Tinggi gambar (default: 540)\n"
                << "  --samples <n>    Sampel per piksel (default: 100)\n"
                << "  --depth <n>      Batas pantulan sinar (default: 30)\n"
                << "  --threads <n>    Jumlah thread CPU (default: otomatis)\n"
                << "  --output <path>  File output PNG (default: output/render.png)\n";
      std::exit(0);
    }
  }

  return config;
}

}  // namespace rt
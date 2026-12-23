#include "rt/render/renderer.hpp"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <iostream>
#include <limits>
#include <thread>

#include "rt/materials/material.hpp"
#include "rt/render/thread_pool.hpp"
#include "rt/utils/random.hpp"

namespace rt {

Color Renderer::trace_ray(const Ray& r, const Scene& scene, int depth) const {
  if (depth <= 0) return {0.0, 0.0, 0.0};

  HitRecord rec;
  if (!scene.hit(r, 0.001, std::numeric_limits<double>::infinity(), rec)) {
    return scene.background_color(r);
  }

  Ray scattered;
  Color attenuation;
  Color emitted = rec.mat->emitted();

  if (!rec.mat->scatter(r, rec, attenuation, scattered)) {
    return emitted;
  }

  return emitted + attenuation * trace_ray(scattered, scene, depth - 1);
}

std::vector<uint8_t> Renderer::render(const Scene& scene, const Camera& camera,
                                      const RenderConfig& config) const {
  const int width = config.width;
  const int height = config.height;
  const int samples = config.samples_per_pixel;
  const int max_depth = config.max_depth;

  size_t num_threads = config.threads > 0
                           ? static_cast<size_t>(config.threads)
                           : std::thread::hardware_concurrency();
  if (num_threads == 0) num_threads = 4;

  std::vector<uint8_t> pixels(static_cast<size_t>(width) * height * 3, 0);

  // Membagi kanvas menjadi ubin (tile) 32x32 piksel
  constexpr int tile_size = 32;
  int tiles_x = (width + tile_size - 1) / tile_size;
  int tiles_y = (height + tile_size - 1) / tile_size;
  int total_tiles = tiles_x * tiles_y;
  std::atomic<int> completed_tiles{0};

  std::cout << "Merender " << width << "x" << height << " | " << samples
            << " samples | " << num_threads << " threads...\n";

  ThreadPool pool(num_threads);

  for (int ty = 0; ty < tiles_y; ++ty) {
    for (int tx = 0; tx < tiles_x; ++tx) {
      pool.enqueue([&, tx, ty]() {
        int x_start = tx * tile_size;
        int y_start = ty * tile_size;
        int x_end = std::min(x_start + tile_size, width);
        int y_end = std::min(y_start + tile_size, height);

        for (int j = y_start; j < y_end; ++j) {
          for (int i = x_start; i < x_end; ++i) {
            Color pixel_color(0.0, 0.0, 0.0);
            for (int s = 0; s < samples; ++s) {
              double u = (i + random_double()) / (width - 1);
              double v = ((height - 1 - j) + random_double()) / (height - 1);
              Ray r = camera.get_ray(u, v);
              pixel_color += trace_ray(r, scene, max_depth);
            }

            // Rata-rata sampel dan gamma correction (gamma 2.0)
            double scale = 1.0 / samples;
            double r_val = std::sqrt(std::max(0.0, pixel_color.x * scale));
            double g_val = std::sqrt(std::max(0.0, pixel_color.y * scale));
            double b_val = std::sqrt(std::max(0.0, pixel_color.z * scale));

            size_t idx = (static_cast<size_t>(j) * width + i) * 3;
            pixels[idx + 0] =
                static_cast<uint8_t>(255.999 * std::clamp(r_val, 0.0, 1.0));
            pixels[idx + 1] =
                static_cast<uint8_t>(255.999 * std::clamp(g_val, 0.0, 1.0));
            pixels[idx + 2] =
                static_cast<uint8_t>(255.999 * std::clamp(b_val, 0.0, 1.0));
          }
        }

        int done = ++completed_tiles;
        if (done % 10 == 0 || done == total_tiles) {
          int pct = (done * 100) / total_tiles;
          std::cout << "\rProgres: " << pct << "% (" << done << "/"
                    << total_tiles << " tiles)" << std::flush;
        }
      });
    }
  }

  pool.wait_all();
  std::cout << "\n";
  return pixels;
}

}  // namespace rt
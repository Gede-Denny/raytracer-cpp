#include <iomanip>
#include <iostream>
#include <memory>

#include "rt/core/camera.hpp"
#include "rt/core/scene.hpp"
#include "rt/geometry/sphere.hpp"
#include "rt/geometry/triangle.hpp"
#include "rt/materials/dielectric.hpp"
#include "rt/materials/emissive.hpp"
#include "rt/materials/lambertian.hpp"
#include "rt/materials/metal.hpp"
#include "rt/render/renderer.hpp"
#include "rt/utils/cli.hpp"
#include "rt/utils/image_writer.hpp"
#include "rt/utils/random.hpp"
#include "rt/utils/timer.hpp"

rt::Scene build_demo_scene() {
  rt::Scene scene;

  // Lantai
  auto ground_mat = std::make_shared<rt::Lambertian>(rt::Color(0.45, 0.45, 0.48));
  scene.add(std::make_shared<rt::Sphere>(rt::Point3(0, -1000, 0), 1000.0, ground_mat));

  // Tiga bola utama: Kaca, Matte, dan Logam
  auto glass_mat = std::make_shared<rt::Dielectric>(1.5);
  scene.add(std::make_shared<rt::Sphere>(rt::Point3(0, 1, 0), 1.0, glass_mat));

  auto matte_mat = std::make_shared<rt::Lambertian>(rt::Color(0.7, 0.25, 0.2));
  scene.add(std::make_shared<rt::Sphere>(rt::Point3(-2.4, 1, 0), 1.0, matte_mat));

  auto metal_mat = std::make_shared<rt::Metal>(rt::Color(0.85, 0.78, 0.65), 0.05);
  scene.add(std::make_shared<rt::Sphere>(rt::Point3(2.4, 1, 0), 1.0, metal_mat));

  // Sumber cahaya (bola bercahaya di atas)
  auto light_mat = std::make_shared<rt::Emissive>(rt::Color(4.0, 3.8, 3.2));
  scene.add(std::make_shared<rt::Sphere>(rt::Point3(0, 5.5, -1.5), 1.2, light_mat));

  // Piramida kecil dari 4 segitiga di belakang kanan
  auto pyramid_mat = std::make_shared<rt::Metal>(rt::Color(0.25, 0.65, 0.8), 0.15);
  rt::Point3 p0(3.5, 0.0, -2.5);
  rt::Point3 p1(5.0, 0.0, -2.5);
  rt::Point3 p2(4.25, 0.0, -3.8);
  rt::Point3 apex(4.25, 1.5, -3.0);
  scene.add(std::make_shared<rt::Triangle>(p0, p1, apex, pyramid_mat));
  scene.add(std::make_shared<rt::Triangle>(p1, p2, apex, pyramid_mat));
  scene.add(std::make_shared<rt::Triangle>(p2, p0, apex, pyramid_mat));

  // Bola-bola kecil acak untuk menguji akselerasi BVH
  for (int a = -6; a < 6; ++a) {
    for (int b = -6; b < 6; ++b) {
      rt::Point3 center(a + 0.85 * rt::random_double(), 0.2,
                        b + 0.85 * rt::random_double());
      if ((center - rt::Point3(0, 0.2, 0)).length() < 1.5 ||
          (center - rt::Point3(-2.4, 0.2, 0)).length() < 1.5 ||
          (center - rt::Point3(2.4, 0.2, 0)).length() < 1.5) {
        continue;
      }

      double pick = rt::random_double();
      std::shared_ptr<rt::Material> mat;
      if (pick < 0.65) {
        rt::Color col(rt::random_double() * rt::random_double(),
                      rt::random_double() * rt::random_double(),
                      rt::random_double() * rt::random_double());
        mat = std::make_shared<rt::Lambertian>(col);
      } else if (pick < 0.88) {
        rt::Color col(rt::random_double(0.5, 1.0), rt::random_double(0.5, 1.0),
                      rt::random_double(0.5, 1.0));
        mat = std::make_shared<rt::Metal>(col, rt::random_double(0.0, 0.35));
      } else {
        mat = std::make_shared<rt::Dielectric>(1.5);
      }

      scene.add(std::make_shared<rt::Sphere>(center, 0.2, mat));
    }
  }

  scene.build_bvh();
  return scene;
}

int main(int argc, char* argv[]) {
  rt::RenderConfig config = rt::parse_cli(argc, argv);

  rt::Scene scene = build_demo_scene();

  double aspect = static_cast<double>(config.width) / config.height;
  rt::Point3 lookfrom(4.5, 2.2, 7.5);
  rt::Point3 lookat(0.0, 0.8, 0.0);
  rt::Vec3 vup(0.0, 1.0, 0.0);
  double dist_to_focus = (lookfrom - lookat).length();

  rt::Camera camera(lookfrom, lookat, vup, 32.0, aspect, 0.08, dist_to_focus);

  rt::Timer timer;
  rt::Renderer renderer;
  auto pixels = renderer.render(scene, camera, config);
  double elapsed = timer.elapsed_seconds();

  if (rt::write_png(config.output_path, config.width, config.height, pixels)) {
    std::cout << std::fixed << std::setprecision(2)
              << "Selesai dalam " << elapsed << " detik -> "
              << config.output_path << "\n";
  } else {
    std::cerr << "Gagal menyimpan file ke " << config.output_path << "\n";
    return 1;
  }

  return 0;
}
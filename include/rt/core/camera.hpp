#pragma once

#include "rt/core/ray.hpp"
#include "rt/core/vec3.hpp"

namespace rt {

class Camera {
 public:
  Camera(Point3 lookfrom, Point3 lookat, Vec3 vup, double vfov_deg,
         double aspect_ratio, double aperture, double focus_dist);

  Ray get_ray(double u, double v) const;

 private:
  Point3 origin_;
  Point3 lower_left_corner_;
  Vec3 horizontal_;
  Vec3 vertical_;
  Vec3 u_, v_, w_;
  double lens_radius_;
};

}  // namespace rt
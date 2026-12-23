#include "rt/core/camera.hpp"

#include <cmath>

#include "rt/utils/random.hpp"

namespace rt {

Camera::Camera(Point3 lookfrom, Point3 lookat, Vec3 vup, double vfov_deg,
               double aspect_ratio, double aperture, double focus_dist) {
  constexpr double pi = 3.14159265358979323846;
  double theta = vfov_deg * pi / 180.0;
  double h = std::tan(theta / 2.0);
  double viewport_height = 2.0 * h;
  double viewport_width = aspect_ratio * viewport_height;

  w_ = unit_vector(lookfrom - lookat);
  u_ = unit_vector(cross(vup, w_));
  v_ = cross(w_, u_);

  origin_ = lookfrom;
  horizontal_ = focus_dist * viewport_width * u_;
  vertical_ = focus_dist * viewport_height * v_;
  lower_left_corner_ =
      origin_ - horizontal_ / 2.0 - vertical_ / 2.0 - focus_dist * w_;

  lens_radius_ = aperture / 2.0;
}

Ray Camera::get_ray(double s, double t) const {
  Vec3 rd = lens_radius_ * random_in_unit_disk();
  Vec3 offset = u_ * rd.x + v_ * rd.y;

  return Ray(origin_ + offset,
             lower_left_corner_ + s * horizontal_ + t * vertical_ - origin_ -
                 offset);
}

}  // namespace rt
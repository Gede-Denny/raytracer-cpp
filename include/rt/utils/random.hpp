#pragma once

#include <cmath>
#include <random>

#include "rt/core/vec3.hpp"

namespace rt {

// Menggunakan thread_local agar aman dan cepat saat dipakai banyak thread
inline double random_double() {
  thread_local std::mt19937_64 rng(std::random_device{}());
  thread_local std::uniform_real_distribution<double> dist(0.0, 1.0);
  return dist(rng);
}

inline double random_double(double min, double max) {
  return min + (max - min) * random_double();
}

inline int random_int(int min, int max) {
  return static_cast<int>(random_double(min, max + 1));
}

inline Vec3 random_vec3(double min, double max) {
  return {random_double(min, max), random_double(min, max),
          random_double(min, max)};
}

inline Vec3 random_in_unit_sphere() {
  while (true) {
    Vec3 p = random_vec3(-1.0, 1.0);
    if (p.length_squared() < 1.0) return p;
  }
}

inline Vec3 random_unit_vector() {
  return unit_vector(random_in_unit_sphere());
}

inline Vec3 random_in_unit_disk() {
  while (true) {
    Vec3 p(random_double(-1.0, 1.0), random_double(-1.0, 1.0), 0.0);
    if (p.length_squared() < 1.0) return p;
  }
}

}  // namespace rt
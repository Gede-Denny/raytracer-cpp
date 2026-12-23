#pragma once

#include <cmath>
#include <iostream>

namespace rt {

struct Vec3 {
  double x = 0.0;
  double y = 0.0;
  double z = 0.0;

  Vec3() = default;
  Vec3(double x, double y, double z) : x(x), y(y), z(z) {}

  Vec3 operator-() const { return {-x, -y, -z}; }

  double operator[](int i) const {
    if (i == 0) return x;
    if (i == 1) return y;
    return z;
  }

  Vec3& operator+=(const Vec3& v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }

  Vec3& operator*=(double t) {
    x *= t;
    y *= t;
    z *= t;
    return *this;
  }

  Vec3& operator/=(double t) { return *this *= (1.0 / t); }

  double length_squared() const { return x * x + y * y + z * z; }
  double length() const { return std::sqrt(length_squared()); }

  bool near_zero() const {
    constexpr double eps = 1e-8;
    return (std::fabs(x) < eps) && (std::fabs(y) < eps) && (std::fabs(z) < eps);
  }
};

using Point3 = Vec3;
using Color = Vec3;

inline Vec3 operator+(const Vec3& u, const Vec3& v) {
  return {u.x + v.x, u.y + v.y, u.z + v.z};
}

inline Vec3 operator-(const Vec3& u, const Vec3& v) {
  return {u.x - v.x, u.y - v.y, u.z - v.z};
}

inline Vec3 operator*(const Vec3& u, const Vec3& v) {
  return {u.x * v.x, u.y * v.y, u.z * v.z};
}

inline Vec3 operator*(double t, const Vec3& v) {
  return {t * v.x, t * v.y, t * v.z};
}

inline Vec3 operator*(const Vec3& v, double t) { return t * v; }

inline Vec3 operator/(const Vec3& v, double t) { return (1.0 / t) * v; }

inline double dot(const Vec3& u, const Vec3& v) {
  return u.x * v.x + u.y * v.y + u.z * v.z;
}

inline Vec3 cross(const Vec3& u, const Vec3& v) {
  return {
      u.y * v.z - u.z * v.y,
      u.z * v.x - u.x * v.z,
      u.x * v.y - u.y * v.x
  };
}

inline Vec3 unit_vector(const Vec3& v) { return v / v.length(); }

inline Vec3 reflect(const Vec3& v, const Vec3& n) {
  return v - 2.0 * dot(v, n) * n;
}

inline Vec3 refract(const Vec3& uv, const Vec3& n, double etai_over_etat) {
  double cos_theta = std::fmin(dot(-uv, n), 1.0);
  Vec3 r_out_perp = etai_over_etat * (uv + cos_theta * n);
  Vec3 r_out_parallel =
      -std::sqrt(std::fabs(1.0 - r_out_perp.length_squared())) * n;
  return r_out_perp + r_out_parallel;
}

}  // namespace rt
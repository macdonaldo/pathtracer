#pragma once

#include <cmath>
#include <concepts>
#include <fstream>
#include <iostream>

#include "math.h"

template <std::floating_point T, int N> class vec {
public:
  T values[N];

  vec() {};
  explicit vec(T val) {
    for (int i = 0; i < N; i++)
      values[i] = val;
  }
  explicit vec(T x, T y)
    requires(N == 2)
      : values{x, y} {}
  explicit vec(T x, T y, T z)
    requires(N == 3)
      : values{x, y, z} {}

  const T &x() const
    requires(N >= 1)
  {
    return values[0];
  }
  const T &y() const
    requires(N >= 2)
  {
    return values[1];
  }
  const T &z() const
    requires(N >= 3)
  {
    return values[2];
  }

  vec operator-() const {
    vec v;
    for (int i = 0; i < N; i++)
      v[i] = -values[i];
    return v;
  }
  T operator[](int i) const { return values[i]; }
  T &operator[](int i) { return values[i]; }
  vec &operator+=(const vec &v) {
    for (int i = 0; i < N; i++)
      values[i] += v[i];
    return *this;
  }
  vec &operator*=(T t) {
    for (int i = 0; i < N; i++)
      values[i] *= t;
    return *this;
  }
  vec &operator/=(T t) {
    for (int i = 0; i < N; i++)
      values[i] *= 1 / t;
    return *this;
  }

  T length() const { return std::sqrt(dot(*this, *this)); }
  vec normalize() { return *this / length(); }
};

using vec3 = vec<double, 3>;
using vec2 = vec<double, 3>;
using point3 = vec<double, 3>;

// Utility functions

template <std::floating_point T, int N> std::ostream &operator<<(std::ostream &out, const vec<T, N> &v) {
  for (int i = 0; i < N - 1; i++)
    out << v[i] << ' ';
  out << v[N - 1];
  return out;
}

template <std::floating_point T, int N> vec<T, N> operator+(const vec<T, N> &u, const vec<T, N> &v) {
  vec<T, N> w;
  for (int i = 0; i < N; i++)
    w[i] = u[i] + v[i];
  return w;
}

template <std::floating_point T, int N> vec<T, N> operator-(const vec<T, N> &u, const vec<T, N> &v) {
  vec<T, N> w;
  for (int i = 0; i < N; i++)
    w[i] = u[i] - v[i];
  return w;
}

template <std::floating_point T, int N> vec<T, N> operator*(const vec<T, N> &u, const vec<T, N> &v) {
  vec<T, N> w;
  for (int i = 0; i < N; i++)
    w[i] = u[i] * v[i];
  return w;
}

template <std::floating_point T, int N> vec<T, N> operator*(T t, const vec<T, N> &v) {
  vec<T, N> w;
  for (int i = 0; i < N; i++)
    w[i] = t * v[i];
  return w;
}

template <std::floating_point T, int N> vec<T, N> operator*(const vec<T, N> &v, T t) { return t * v; }

template <std::floating_point T, int N> vec<T, N> operator/(const vec<T, N> &v, T t) { return (1 / t) * v; }

template <std::floating_point T, int N> T dot(const vec<T, N> &u, const vec<T, N> &v) {
  T r = 0.0;
  for (int i = 0; i < N; i++)
    r += u[i] * v[i];
  return r;
}

vec3 cross(const vec3 &u, const vec3 &v) {
  return vec3(u.y() * v.z() - u.z() * v.y(), u.z() * v.x() - u.x() * v.z(), u.x() * v.y() - u.y() * v.x());
}

template <std::floating_point T, int N> vec<T, N> mix(const vec<T, N> &u, const vec<T, N> &v, T a) {
  vec<T, N> w;
  for (int i = 0; i < N; i++)
    w[i] = mix(u[i], v[i], a);
  return w;
}

/// Returns a vector to a random point in the [-.5, -.5] - [+.5, +.5] unit square
template <std::floating_point T> inline vec<T, 3> sample_square() {
  return vec<T, 3>(random<T>() - 0.5, random<T>() - 0.5, 0.0);
}
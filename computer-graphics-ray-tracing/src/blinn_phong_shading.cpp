#include "blinn_phong_shading.h"
#include "first_hit.h"
#include "Sphere.h"
#include <limits>
#include <cmath>

static inline double fade(double t)
{
  return t * t * (3.0 - 2.0 * t);
}

static inline double lerp(double a, double b, double t)
{
  return a + t * (b - a);
}

static inline double hash3i(int x, int y, int z)
{
  unsigned int h = (unsigned int)x * 374761393u
                 + (unsigned int)y * 668265263u
                 + (unsigned int)z * 2147483647u;
  h ^= h >> 13;
  h *= 1274126177u;
  h ^= h >> 16;
  return (double)(h & 0x00FFFFFFu) / (double)0x01000000u;
}

static double value_noise(const Eigen::Vector3d &p)
{
  int ix = (int)std::floor(p.x());
  int iy = (int)std::floor(p.y());
  int iz = (int)std::floor(p.z());

  double fx = p.x() - (double)ix;
  double fy = p.y() - (double)iy;
  double fz = p.z() - (double)iz;

  double u = fade(fx);
  double v = fade(fy);
  double w = fade(fz);

  double c000 = hash3i(ix    , iy    , iz    );
  double c100 = hash3i(ix + 1, iy    , iz    );
  double c010 = hash3i(ix    , iy + 1, iz    );
  double c110 = hash3i(ix + 1, iy + 1, iz    );
  double c001 = hash3i(ix    , iy    , iz + 1);
  double c101 = hash3i(ix + 1, iy    , iz + 1);
  double c011 = hash3i(ix    , iy + 1, iz + 1);
  double c111 = hash3i(ix + 1, iy + 1, iz + 1);

  double x00 = lerp(c000, c100, u);
  double x10 = lerp(c010, c110, u);
  double x01 = lerp(c001, c101, u);
  double x11 = lerp(c011, c111, u);

  double y0 = lerp(x00, x10, v);
  double y1 = lerp(x01, x11, v);

  double value = lerp(y0, y1, w);
  return value;
}

static double fbm(const Eigen::Vector3d &p, int octaves)
{
  double f = 1.0;
  double a = 0.5;
  double sum = 0.0;
  for (int i = 0; i < octaves; i++)
  {
    sum += a * value_noise(p * f);
    f *= 2.0;
    a *= 0.5;
  }
  return sum;
}

Eigen::Vector3d blinn_phong_shading(
  const Ray & ray,
  const int & hit_id, 
  const double & t,
  const Eigen::Vector3d & n,
  const std::vector< std::shared_ptr<Object> > & objects,
  const std::vector<std::shared_ptr<Light> > & lights)
{
  const Eigen::Vector3d q = ray.origin + t * ray.direction;
  const Eigen::Vector3d v = (-ray.direction).normalized();
  const Material & m = *objects[hit_id]->material;

  Eigen::Vector3d kd = m.kd;
  Eigen::Vector3d ks = m.ks;
  double phong_exp = m.phong_exponent;

  const Sphere *sphere = dynamic_cast<const Sphere *>(objects[hit_id].get());
  if (sphere != nullptr) {
    Eigen::Vector3d p = q * 10.0;

    double turb = fbm(p, 5);
    turb = turb * 2.0 - 1.0;

    double coord = p.x() + 0.3 * p.y() + 0.1 * p.z();

    double marble = 0.5 + 0.5 * std::sin(coord + 5.0 * turb);
    marble = std::pow(marble, 1.5);

    Eigen::Vector3d base(0.93, 0.95, 0.98);
    Eigen::Vector3d vein(0.35, 0.50, 0.85);

    kd = marble * vein + (1.0 - marble) * base;
    ks = 0.7 * ks;
    phong_exp = 250.0;
  }

  Eigen::Vector3d colour = m.ka * 0.1;
  const double offset = 1e-6;

  for (int i = 0; i < (int)lights.size(); i++)
  {
    Eigen::Vector3d l; 
    double max_t;
    lights[i]->direction(q, l, max_t);

    Ray shadow; 
    shadow.origin = q + offset * n; 
    shadow.direction = l;
    int shadow_id; 
    double shadow_t; 
    Eigen::Vector3d shadow_normal;
    if (first_hit(shadow, offset, objects, shadow_id, shadow_t, shadow_normal) && shadow_t < max_t) 
      continue;

    double ndotl = std::max(0.0, n.dot(l));
    Eigen::Vector3d h = (l + v).normalized();
    double ndoth = std::max(0.0, n.dot(h));

    colour += kd.cwiseProduct(lights[i]->I) * ndotl
           + ks.cwiseProduct(lights[i]->I) * std::pow(ndoth, phong_exp);
  }

  return colour;
}

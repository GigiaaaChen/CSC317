#include "raycolor.h"
#include "first_hit.h"
#include "blinn_phong_shading.h"
#include "reflect.h"
#include "Sphere.h"
#include <cmath>

bool raycolor(
  const Ray & ray, 
  const double min_t,
  const std::vector< std::shared_ptr<Object> > & objects,
  const std::vector< std::shared_ptr<Light> > & lights,
  const int num_recursive_calls,
  Eigen::Vector3d & rgb)
{
  if (num_recursive_calls >= 10) {
    return false;
  }

  int hit_id; 
  double t; 
  Eigen::Vector3d n;

  const bool hit = first_hit(ray, min_t, objects, hit_id, t, n);
  if (!hit) {
    rgb = Eigen::Vector3d(0,0,0);
    return false;
  }

  rgb = blinn_phong_shading(ray, hit_id, t, n, objects, lights);

  const Material & m = *objects[hit_id]->material;
  if (m.km.maxCoeff() <= 0.0) {
    return true;
  }

  const double min_t_reflect = 1.0e-6;
  const Eigen::Vector3d q = ray.origin + t * ray.direction;

  const Sphere *sphere = dynamic_cast<const Sphere *>(objects[hit_id].get());
  bool use_glossy = (sphere != nullptr && m.km.maxCoeff() < 0.8);

  if (use_glossy) {
    Eigen::Vector3d n_norm = n.normalized();
    Eigen::Vector3d w = reflect(ray.direction, n_norm).normalized();

    Eigen::Vector3d a;
    if (std::fabs(w.x()) > 0.9) {
      a = Eigen::Vector3d(0.0, 1.0, 0.0);
    } else {
      a = Eigen::Vector3d(1.0, 0.0, 0.0);
    }

    Eigen::Vector3d u = w.cross(a).normalized();
    Eigen::Vector3d v = w.cross(u);

    const double PI = 3.14159265358979323846;
    const double roughness = 0.15;
    const int num_samples = 8;

    Eigen::Vector3d sum_reflected(0.0, 0.0, 0.0);

    for (int s = 0; s < num_samples; ++s) {
      double r1 = (s + 0.5) / (double)num_samples;
      double theta = roughness * std::sqrt(r1);
      double phi = 2.0 * PI * r1;

      Eigen::Vector3d dir =
        std::cos(theta) * w +
        std::sin(theta) * (std::cos(phi) * u + std::sin(phi) * v);
      dir.normalize();

      Ray r;
      r.origin = q + min_t_reflect * n_norm;
      r.direction = dir;

      Eigen::Vector3d reflected_sample(0.0, 0.0, 0.0);
      if (raycolor(r, min_t_reflect, objects, lights, num_recursive_calls + 1, reflected_sample)) {
        sum_reflected += reflected_sample;
      }
    }

    if (num_samples > 0) {
      Eigen::Vector3d reflected = sum_reflected / (double)num_samples;
      rgb += m.km.cwiseProduct(reflected);
    }
  } else {
    Ray r;
    r.origin = q;
    r.direction = reflect(ray.direction, n);

    Eigen::Vector3d reflected(0,0,0);
    if (raycolor(r, min_t_reflect, objects, lights, num_recursive_calls + 1, reflected)) {
      rgb += m.km.cwiseProduct(reflected);
    }
  }

  return true;
}

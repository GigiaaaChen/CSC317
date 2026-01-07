#include "ray_intersect_box.h"
#include <cmath>
#include <limits>

bool ray_intersect_box(
  const Ray & ray,
  const BoundingBox& box,
  const double min_t,
  const double max_t)
{
  ////////////////////////////////////////////////////////////////////////////
  const double EPS = 1e-12;
  const double INF = std::numeric_limits<double>::infinity();

  double ex = ray.origin[0], dx = ray.direction[0];
  double ey = ray.origin[1], dy = ray.direction[1];
  double ez = ray.origin[2], dz = ray.direction[2];

  double xmin = box.min_corner[0], xmax = box.max_corner[0];
  double ymin = box.min_corner[1], ymax = box.max_corner[1];
  double zmin = box.min_corner[2], zmax = box.max_corner[2];

  double tx_min, tx_max, ty_min, ty_max, tz_min, tz_max;

  if (std::abs(dx) < EPS) {
    if (ex < xmin || ex > xmax) return false;
    tx_min = -INF; tx_max = INF;
  } else {
    double t1 = (xmin - ex) / dx;
    double t2 = (xmax - ex) / dx;
    tx_min = std::min(t1, t2);
    tx_max = std::max(t1, t2);
  }

  if (std::abs(dy) < EPS) {
    if (ey < ymin || ey > ymax) return false;
    ty_min = -INF; ty_max = INF;
  } else {
    double t1 = (ymin - ey) / dy;
    double t2 = (ymax - ey) / dy;
    ty_min = std::min(t1, t2);
    ty_max = std::max(t1, t2);
  }

  if (std::abs(dz) < EPS) {
    if (ez < zmin || ez > zmax) return false;
    tz_min = -INF; tz_max = INF;
  } else {
    double t1 = (zmin - ez) / dz;
    double t2 = (zmax - ez) / dz;
    tz_min = std::min(t1, t2);
    tz_max = std::max(t1, t2);
  }

  double t_enter = std::max(std::max(tx_min, std::max(ty_min, tz_min)), min_t);
  double t_exit  = std::min(std::min(tx_max, std::min(ty_max, tz_max)), max_t);

  if (t_enter > t_exit) return false;

  bool intersects = (t_exit >= t_enter);
  return intersects;
  ////////////////////////////////////////////////////////////////////////////
}

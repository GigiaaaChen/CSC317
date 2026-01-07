#include "AABBTree.h"
#include <algorithm>

bool AABBTree::ray_intersect(
  const Ray& ray,
  const double min_t,
  const double max_t,
  double & t,
  std::shared_ptr<Object> & descendant) const 
{
  ////////////////////////////////////////////////////////////////////////////
  if (!ray_intersect_box(ray, this->box, min_t, max_t)) {
    return false;
  }

  double d_closest_hit = max_t;
  double t_left = 0.0;
  double t_right = 0.0;

  std::shared_ptr<Object> d_left;
  std::shared_ptr<Object> d_right;

  bool hit_left = false;
  bool hit_right = false;

  if (left) {
    hit_left = left->ray_intersect(ray, min_t, d_closest_hit, t_left, d_left);
    if (hit_left) {
      d_closest_hit = t_left;
    }
  }

  if (right) {
    hit_right = right->ray_intersect(ray, min_t, d_closest_hit, t_right, d_right);
    if (hit_right) {
    d_closest_hit = std::min(d_closest_hit, t_right);
    }
  }

  if (hit_left && hit_right) {
    if (t_left < t_right) {
      t = t_left;
      if (d_left) {
        descendant = d_left;
      } else {
        descendant = left;
      }
    } else {
      t = t_right;
      if (d_right) {
        descendant = d_right;
      } else {
        descendant = right;
      }
    }
    return true;
  }

  if (hit_left) {
    t = t_left;
    if (d_left) {
      descendant = d_left;
    } else {
      descendant = left;
    }
    return true;
  }

  if (hit_right) {
    t = t_right;
    if (d_right) {
      descendant = d_right;
    } else {
      descendant = right;
    }
    return true;
  }

  return false;
  ////////////////////////////////////////////////////////////////////////////
}

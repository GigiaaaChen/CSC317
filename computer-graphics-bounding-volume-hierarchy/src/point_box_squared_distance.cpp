#include "point_box_squared_distance.h"

double point_box_squared_distance(
  const Eigen::RowVector3d & query,
  const BoundingBox & box)
{
  ////////////////////////////////////////////////////////////////////////////
  double sqr_d = 0.0;

  if (query[0] < box.min_corner[0]) {
    double diff = box.min_corner[0] - query[0];
    sqr_d += diff * diff;
  } 
  else if (query[0] > box.max_corner[0]) {
    double diff = query[0] - box.max_corner[0];
    sqr_d += diff * diff;
  }

  if (query[1] < box.min_corner[1]) {
    double diff = box.min_corner[1] - query[1];
    sqr_d += diff * diff;
  } 
  else if (query[1] > box.max_corner[1]) {
    double diff = query[1] - box.max_corner[1];
    sqr_d += diff * diff;
  }

  if (query[2] < box.min_corner[2]) {
    double diff = box.min_corner[2] - query[2];
    sqr_d += diff * diff;
  } 
  else if (query[2] > box.max_corner[2]) {
    double diff = query[2] - box.max_corner[2];
    sqr_d += diff * diff;
  }

  return sqr_d;
  ////////////////////////////////////////////////////////////////////////////
}

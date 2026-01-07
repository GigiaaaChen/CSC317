#include "triangle_triangle_intersection.h"
#include "ray_intersect_triangle.h"
#include "insert_triangle_into_box.h"
#include "box_box_intersect.h"

bool triangle_triangle_intersection(
  const Eigen::RowVector3d & A0,
  const Eigen::RowVector3d & A1,
  const Eigen::RowVector3d & A2,
  const Eigen::RowVector3d & B0,
  const Eigen::RowVector3d & B1,
  const Eigen::RowVector3d & B2)
{
  ////////////////////////////////////////////////////////////////////////////
  BoundingBox boxA, boxB;
  boxA.min_corner = boxA.max_corner = A0;
  boxB.min_corner = boxB.max_corner = B0;
  insert_triangle_into_box(A0, A1, A2, boxA);
  insert_triangle_into_box(B0, B1, B2, boxB);
  if (!box_box_intersect(boxA, boxB)) return false;

  double t = 0.0;

  Ray rA0(A0, A1 - A0);
  Ray rA1(A1, A2 - A1);
  Ray rA2(A2, A0 - A2);
  Ray rB0(B0, B1 - B0);
  Ray rB1(B1, B2 - B1);
  Ray rB2(B2, B0 - B2);

  if (ray_intersect_triangle(rA0, B0, B1, B2, 0.0, 1.0, t)) return true;
  if (ray_intersect_triangle(rA1, B0, B1, B2, 0.0, 1.0, t)) return true;
  if (ray_intersect_triangle(rA2, B0, B1, B2, 0.0, 1.0, t)) return true;

  if (ray_intersect_triangle(rB0, A0, A1, A2, 0.0, 1.0, t)) return true;
  if (ray_intersect_triangle(rB1, A0, A1, A2, 0.0, 1.0, t)) return true;
  if (ray_intersect_triangle(rB2, A0, A1, A2, 0.0, 1.0, t)) return true;

  return false;
  ////////////////////////////////////////////////////////////////////////////
}

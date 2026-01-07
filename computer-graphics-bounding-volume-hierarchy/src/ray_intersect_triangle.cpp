#include "ray_intersect_triangle.h"
#include <cmath>
#include <Eigen/Dense> 

bool ray_intersect_triangle(
  const Ray & ray,
  const Eigen::RowVector3d & A,
  const Eigen::RowVector3d & B,
  const Eigen::RowVector3d & C,
  const double min_t,
  const double max_t,
  double & t)
{
  ////////////////////////////////////////////////////////////////////////////
  const double offset = 1e-10; 

  // p(t) = e + t d
  const Eigen::Vector3d e = ray.origin.transpose();
  const Eigen::Vector3d d = ray.direction.transpose();

  // A + alpha (B-A) + beta (C-A)
  const Eigen::Vector3d a  = A.transpose();
  const Eigen::Vector3d t1 = (B - A).transpose();
  const Eigen::Vector3d t2 = (C - A).transpose();

  // [t1 t2 -d] * [alpha, beta, t]^T = e - A
  Eigen::Matrix3d E;
  E.col(0) = t1;
  E.col(1) = t2;
  E.col(2) = -d;

  // Parallel or degenerate if determinant is near zero
  double det = E.determinant();
  if (std::abs(det) < offset) {
    return false;
  }
  
  // Solve for alpha, beta, t
  const Eigen::Vector3d x = E.inverse() * (e - a);

  const double alpha = x[0];
  const double beta = x[1];
  const double tTemp = x[2];


  if (alpha < 0.0 || beta < 0.0 || alpha + beta > 1.0) return false;
  if (tTemp < min_t || tTemp > max_t) return false;

  t = tTemp;
  return true;
  ////////////////////////////////////////////////////////////////////////////
}

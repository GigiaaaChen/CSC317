#include "Triangle.h"
#include "Ray.h"
#include <cmath>
#include <Eigen/Dense>

bool Triangle::intersect(
  const Ray & ray, const double min_t, double & t, Eigen::Vector3d & n) const
{
  ////////////////////////////////////////////////////////////////////////////
  //p0 = a*t1 + b*t2
  //a, b >= 0
  //a + b < = 1
  Eigen::Vector3d e  = ray.origin;
  Eigen::Vector3d d  = ray.direction;

  //get three vertices
  const Eigen::Vector3d &A = std::get<0>(corners);
  const Eigen::Vector3d &B = std::get<1>(corners);
  const Eigen::Vector3d &C = std::get<2>(corners);

  double alpha, beta, tTemp;

  //t1
  Eigen::Vector3d t1 = B - A;
  //t2
  Eigen::Vector3d t2 = C - A;

  //[t1, t2, -d]
  //e - A = [t1, t2, -d]* [a, b, t]^-T
  Eigen::Matrix3d E;
  E.col(0) = t1;
  E.col(1) = t2;
  E.col(2) = -d;

  Eigen::Vector3d x = E.inverse() * (e - A);
  alpha = x[0];
  beta  = x[1];
  tTemp = x[2];

  if (tTemp < min_t) {
    return false;
  }

  if (alpha>= 0.0 && beta >= 0.0 && alpha + beta <= 1.0){
    t = tTemp;
    n = t1.cross(t2).normalized();
    return true;
  }

  return false;
  ////////////////////////////////////////////////////////////////////////////
}

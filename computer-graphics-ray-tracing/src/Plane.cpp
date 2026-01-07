#include "Plane.h"
#include "Ray.h"
#include <cmath>

bool Plane::intersect(
  const Ray & ray, const double min_t, double & t, Eigen::Vector3d & n) const
{
  ////////////////////////////////////////////////////////////////////////////
  
  // n*(q - p0) = 0
  // n*((e + t*d) - p0) = 0
  // t = (-n*(e - p0))/(n*d) 

  Eigen::Vector3d N  = normal;
  Eigen::Vector3d e  = ray.origin;
  Eigen::Vector3d d  = ray.direction;
  Eigen::Vector3d p0 = point;  
  double tTemp;

  // n*d cannot be 0 
  double Denominator = N.dot(d);

  if (Denominator != 0.0) {
    tTemp = (p0 - e).dot(N) / Denominator;
    if (tTemp < min_t) {
      return false;
    } else {
      t = tTemp;
      n = N.normalized();
      return true;
    }
  }
  return false;
}

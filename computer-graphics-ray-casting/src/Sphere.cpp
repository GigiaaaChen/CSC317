#include "Sphere.h"
#include "Ray.h"
#include <math.h>

bool Sphere::intersect(
  const Ray & ray, const double min_t, double & t, Eigen::Vector3d & n) const
{
  ////////////////////////////////////////////////////////////////////////////
  //(e + td - c)*(e + td - c) - r^2 = 0
  //(d^2)t^2 + 2d * (e - c)t + (e - c) * (e - c) - r^2 = 0
  //At^2 + Bt + C = 0
  Eigen::Vector3d e  = ray.origin;
  Eigen::Vector3d d  = ray.direction;
  Eigen::Vector3d c0 = center;
  Eigen::Vector3d p;
  double r = radius;

  double a = d.dot(d);
  double b = 2*d.dot(e - c0);
  double c = (e - c0).dot(e - c0) - r*r;

  double discriminant = b*b - 4*a*c;
  double root1, root2;

  if (a == 0){
    return false;
  }
  
  if ((discriminant) < 0){
    return false;
  }

  root1 = (-b - sqrt(discriminant)) / (2*a);
  root2 = (-b + sqrt(discriminant)) / (2*a);

  if (root1 >= min_t){
    t = root1;
  }else if (root2 >= min_t){
    t = root2;
  }else{
    return false;
  }

  p = e + t * d;
  n = (p - c0).normalized();
  return true;
  ////////////////////////////////////////////////////////////////////////////
}

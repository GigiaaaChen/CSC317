#include "first_hit.h"
#include <limits>

bool first_hit(
  const Ray & ray, 
  const double min_t,
  const std::vector< std::shared_ptr<Object> > & objects,
  int & hit_id, 
  double & t,
  Eigen::Vector3d & n)
{
  ////////////////////////////////////////////////////////////////////////////
  t = std::numeric_limits<double>::infinity();
  n = Eigen::Vector3d(0.0, 0.0, 0.0);
  hit_id = -1;

  Eigen::Vector3d nTemp;
  double tTemp;

  for (int i = 0; i < static_cast<int>(objects.size()); i++) {
    const Object & obj = *objects[i];
    
    if (obj.intersect(ray, min_t, tTemp, nTemp)) {
      if (tTemp < t){
        t = tTemp;
        n = nTemp;
        hit_id = i;
      }
    }
  }

  return hit_id != -1;
  ////////////////////////////////////////////////////////////////////////////
}

#include <Eigen/Core>

Eigen::Vector3d reflect(const Eigen::Vector3d & in, const Eigen::Vector3d & n)
{
  ////////////////////////////////////////////////////////////////////////////
  
// r = in - 2(n⋅in)n
Eigen::Vector3d in_normalize = in.normalized();
Eigen::Vector3d n_normalize  = n.normalized();
Eigen::Vector3d r = in_normalize - 2.0 * (in_normalize.dot(n_normalize)) * n_normalize;

return r;

  ////////////////////////////////////////////////////////////////////////////
}

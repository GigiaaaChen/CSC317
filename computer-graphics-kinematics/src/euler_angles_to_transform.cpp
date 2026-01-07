#include "euler_angles_to_transform.h"

Eigen::Affine3d euler_angles_to_transform(
  const Eigen::Vector3d & xzx)
{
  /////////////////////////////////////////////////////////////////////////////
  const double deg2rad = 3.14159265358979323846 / 180.0;

  double a = xzx[0] * deg2rad;
  double b = xzx[1] * deg2rad;
  double c = xzx[2] * deg2rad;

  Eigen::AngleAxisd Rx1(a, Eigen::Vector3d::UnitX());
  Eigen::AngleAxisd Rz (b, Eigen::Vector3d::UnitZ());
  Eigen::AngleAxisd Rx2(c, Eigen::Vector3d::UnitX());

  Eigen::Affine3d A = Eigen::Affine3d::Identity();
  A.linear() = (Rx2 * Rz * Rx1).toRotationMatrix();
  return A;
  /////////////////////////////////////////////////////////////////////////////
}

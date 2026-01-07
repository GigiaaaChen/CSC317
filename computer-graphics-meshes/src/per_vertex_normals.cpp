#include "per_vertex_normals.h"
#include "triangle_area_normal.h"

void per_vertex_normals(
  const Eigen::MatrixXd & V,
  const Eigen::MatrixXi & F,
  Eigen::MatrixXd & N)
{
  N = Eigen::MatrixXd::Zero(V.rows(),3);
  ////////////////////////////////////////////////////////////////////////////
  for (int i = 0; i < F.rows(); i++) {
    Eigen::RowVector3d a = V.row(F(i,0));
    Eigen::RowVector3d b = V.row(F(i,1));
    Eigen::RowVector3d c = V.row(F(i,2));
    Eigen::RowVector3d a_n = triangle_area_normal(a, b, c);
    N.row(F(i,0)) += a_n;
    N.row(F(i,1)) += a_n;
    N.row(F(i,2)) += a_n;
  }

  for (int v = 0; v < N.rows(); v++) {
    double length = N.row(v).norm();
    if (length > 0.0)
      N.row(v) = N.row(v) / length;
    else
      N.row(v) = Eigen::RowVector3d(0, 0, 0);
  }
  ////////////////////////////////////////////////////////////////////////////
}

#include "fast_mass_springs_precomputation_dense.h"
#include "signed_incidence_matrix_dense.h"
#include <Eigen/Dense>

bool fast_mass_springs_precomputation_dense(
  const Eigen::MatrixXd & V,
  const Eigen::MatrixXi & E,
  const double k,
  const Eigen::VectorXd & m,
  const Eigen::VectorXi & b,
  const double delta_t,
  Eigen::VectorXd & r,
  Eigen::MatrixXd & M,
  Eigen::MatrixXd & A,
  Eigen::MatrixXd & C,
  Eigen::LLT<Eigen::MatrixXd> & prefactorization)
{
  /////////////////////////////////////////////////////////////////////////////
  const int num_vertices = static_cast<int>(V.rows());
  const int num_edges = static_cast<int>(E.rows());
  const int num_pins = static_cast<int>(b.size());
  const double dt_squared = delta_t * delta_t;
  const double pin_weight = 1e10;

  M = Eigen::MatrixXd::Zero(num_vertices, num_vertices);
  for(int v = 0; v < num_vertices; v++)
  {
    M(v,v) = m(v);
  }

  signed_incidence_matrix_dense(num_vertices, E, A);

  r.resize(num_edges);
  for(int e = 0; e < num_edges; e++)
  {
    const int v0 = E(e,0);
    const int v1 = E(e,1);
    r(e) = (V.row(v0) - V.row(v1)).norm();
  }

  C = Eigen::MatrixXd::Zero(num_pins, num_vertices);
  for(int i = 0; i < num_pins; i++)
  {
    const int pinned_v = b(i);
    C(i, pinned_v) = 1.0;
  }

  Eigen::MatrixXd Q =
      (1.0 / dt_squared) * M
    + k * A.transpose() * A
    + pin_weight * C.transpose() * C;
  /////////////////////////////////////////////////////////////////////////////
  prefactorization.compute(Q);
  return prefactorization.info() != Eigen::NumericalIssue;
}

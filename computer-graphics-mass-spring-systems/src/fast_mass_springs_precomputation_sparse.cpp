#include "fast_mass_springs_precomputation_sparse.h"
#include "signed_incidence_matrix_sparse.h"
#include <vector>

bool fast_mass_springs_precomputation_sparse(
  const Eigen::MatrixXd & V,
  const Eigen::MatrixXi & springs,
  const double stiffness,
  const Eigen::VectorXd & masses,
  const Eigen::VectorXi & pinned_vertices,
  const double timestep,
  Eigen::VectorXd & rest_lengths,
  Eigen::SparseMatrix<double>  & mass_matrix,
  Eigen::SparseMatrix<double>  & incidence_matrix,
  Eigen::SparseMatrix<double>  & pin_matrix,
  Eigen::SimplicialLLT<Eigen::SparseMatrix<double> > & prefactorization)
{
  /////////////////////////////////////////////////////////////////////////////
  const int vertex_count = static_cast<int>(V.rows());
  const int spring_count = static_cast<int>(springs.rows());
  const int pin_count = static_cast<int>(pinned_vertices.size());

  const double timestep_squared = timestep * timestep;
  const double pin_strength = 1e10;

  rest_lengths.resize(spring_count);
  for(int s = 0; s < spring_count; s++)
  {
    const int vA = springs(s, 0);
    const int vB = springs(s, 1);
    rest_lengths(s) = (V.row(vA) - V.row(vB)).norm();
  }

  std::vector<Eigen::Triplet<double>> mass_triplets;
  for(int v = 0; v < vertex_count; v++)
  {
    mass_triplets.emplace_back(v, v, masses(v));
  }
  mass_matrix.resize(vertex_count, vertex_count);
  mass_matrix.setFromTriplets(mass_triplets.begin(), mass_triplets.end());

  signed_incidence_matrix_sparse(vertex_count, springs, incidence_matrix);

  std::vector<Eigen::Triplet<double>> pin_triplets;
  for(int i = 0; i < pin_count; i++)
  {
    const int pinned_index = pinned_vertices(i);
    pin_triplets.emplace_back(i, pinned_index, 1.0);
  }
  pin_matrix.resize(pin_count, vertex_count);
  pin_matrix.setFromTriplets(pin_triplets.begin(), pin_triplets.end());

  Eigen::SparseMatrix<double> Q(vertex_count, vertex_count);
  Q = (1.0 / timestep_squared) * mass_matrix
    + stiffness * (incidence_matrix.transpose() * incidence_matrix)
    + pin_strength * (pin_matrix.transpose() * pin_matrix);
  /////////////////////////////////////////////////////////////////////////////
  prefactorization.compute(Q);
  return prefactorization.info() != Eigen::NumericalIssue;
}

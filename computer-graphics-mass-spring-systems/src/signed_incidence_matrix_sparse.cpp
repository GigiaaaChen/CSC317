#include "signed_incidence_matrix_sparse.h"
#include <vector>

void signed_incidence_matrix_sparse(
  const int vertex_count,
  const Eigen::MatrixXi & edges,
  Eigen::SparseMatrix<double>  & incidence_matrix)
{
  //////////////////////////////////////////////////////////////////////////////
  const int edge_count = static_cast<int>(edges.rows());

  std::vector<Eigen::Triplet<double>> triplet_entries;

  for(int edge_index = 0; edge_index < edge_count; ++edge_index)
  {
    const int vertex_a = edges(edge_index, 0);
    const int vertex_b = edges(edge_index, 1);

    triplet_entries.emplace_back(edge_index, vertex_a,  1.0);
    triplet_entries.emplace_back(edge_index, vertex_b, -1.0);
  }

  incidence_matrix.resize(edge_count, vertex_count);
  incidence_matrix.setFromTriplets(triplet_entries.begin(), triplet_entries.end());
  //////////////////////////////////////////////////////////////////////////////
}

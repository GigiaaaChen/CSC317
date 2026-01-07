#include "signed_incidence_matrix_dense.h"

void signed_incidence_matrix_dense(
  const int vertex_count,
  const Eigen::MatrixXi & edges,
  Eigen::MatrixXd & incidence_matrix)
{
  //////////////////////////////////////////////////////////////////////////////
  const int edge_count = static_cast<int>(edges.rows());
  incidence_matrix = Eigen::MatrixXd::Zero(edge_count, vertex_count);

  for(int edge_index = 0; edge_index < edge_count; ++edge_index)
  {
    const int vertex_a = edges(edge_index, 0);
    const int vertex_b = edges(edge_index, 1);

    incidence_matrix(edge_index, vertex_a) =  1.0;
    incidence_matrix(edge_index, vertex_b) = -1.0;
  }
  //////////////////////////////////////////////////////////////////////////////
}

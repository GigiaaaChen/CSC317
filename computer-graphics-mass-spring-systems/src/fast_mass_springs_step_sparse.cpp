#include "fast_mass_springs_step_sparse.h"
#include <igl/matlab_format.h>

void fast_mass_springs_step_sparse(
  const Eigen::MatrixXd & V,
  const Eigen::MatrixXi & E,
  const double k,
  const Eigen::VectorXi & b,
  const double delta_t,
  const Eigen::MatrixXd & fext,
  const Eigen::VectorXd & r,
  const Eigen::SparseMatrix<double>  & M,
  const Eigen::SparseMatrix<double>  & A,
  const Eigen::SparseMatrix<double>  & C,
  const Eigen::SimplicialLLT<Eigen::SparseMatrix<double> > & prefactorization,
  const Eigen::MatrixXd & Uprev,
  const Eigen::MatrixXd & Ucur,
  Eigen::MatrixXd & Unext)
{
  //////////////////////////////////////////////////////////////////////////////
  const int vertex_count = static_cast<int>(V.rows());
  const int spring_count = static_cast<int>(E.rows());
  const double pin_weight = 1e10;
  const double timestep_squared = delta_t * delta_t;

  Eigen::MatrixXd predicted_positions(vertex_count, 3);
  for(int vertex_index = 0; vertex_index < vertex_count; ++vertex_index)
  {
    const double mass_value = M.coeff(vertex_index, vertex_index);
    double inverse_mass = 0.0;
    if(mass_value != 0.0)
    {
      inverse_mass = 1.0 / mass_value;
    }

    predicted_positions.row(vertex_index) =
      2.0 * Ucur.row(vertex_index)
      - Uprev.row(vertex_index)
      + timestep_squared * inverse_mass * fext.row(vertex_index);
  }

  Eigen::MatrixXd pin_target_positions = C.transpose() * (C * V);
  pin_target_positions *= pin_weight;

  Unext = Ucur;

  for(int iteration = 0; iteration < 50; ++iteration)
  {
    Eigen::MatrixXd spring_directions(spring_count, 3);
    Eigen::MatrixXd current_spring_vectors = A * Unext;

    for(int spring_index = 0; spring_index < spring_count; ++spring_index)
    {
      Eigen::RowVector3d spring_vector = current_spring_vectors.row(spring_index);
      const double current_length = spring_vector.norm();

      if(current_length > 1e-8)
      {
        spring_directions.row(spring_index) =
          (r(spring_index) / current_length) * spring_vector;
      }
      else
      {
        spring_directions.row(spring_index).setZero();
      }
    }

    Eigen::MatrixXd right_hand_side =
        (1.0 / timestep_squared) * (M * predicted_positions)
      + k * (A.transpose() * spring_directions)
      + pin_target_positions;

    Unext = prefactorization.solve(right_hand_side);
  }
  //////////////////////////////////////////////////////////////////////////////
}

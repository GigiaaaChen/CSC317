#include "nearest_neighbor_brute_force.h"
#include <limits>

void nearest_neighbor_brute_force(
  const Eigen::MatrixXd & points,
  const Eigen::RowVector3d & query,
  int & closest_point_index,
  double & closest_point_squared_distance)
{
  ////////////////////////////////////////////////////////////////////////////
  const int total_points = static_cast<int>(points.rows());
  int point_index = 0;
  double diff_x = 0.0, diff_y = 0.0, diff_z = 0.0;
  double distance_squared = 0.0;

  closest_point_index = -1;
  closest_point_squared_distance = std::numeric_limits<double>::infinity();

  for (point_index = 0; point_index < total_points; point_index++)
  {
    diff_x = points(point_index, 0) - query[0];
    diff_y = points(point_index, 1) - query[1];
    diff_z = points(point_index, 2) - query[2];

    distance_squared = diff_x * diff_x + diff_y * diff_y + diff_z * diff_z;

    if (distance_squared < closest_point_squared_distance)
    {
      closest_point_squared_distance = distance_squared;
      closest_point_index = point_index;
    }
  }
  ////////////////////////////////////////////////////////////////////////////
}

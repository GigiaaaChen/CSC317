#include "per_corner_normals.h"
#include "triangle_area_normal.h"
// Hint:
#include "vertex_triangle_adjacency.h"
#include <vector>
#include <cmath>
static constexpr double PI = 3.14159265358979323846;

void per_corner_normals(
  const Eigen::MatrixXd & V,
  const Eigen::MatrixXi & F,
  const double corner_threshold,
  Eigen::MatrixXd & N)
{
  N = Eigen::MatrixXd::Zero(F.rows() * 3, 3);
  ////////////////////////////////////////////////////////////////////////////
  std::vector<std::vector<int>> vertex_to_faces;
  vertex_triangle_adjacency(F, static_cast<int>(V.rows()), vertex_to_faces);

  Eigen::MatrixXd face_unit_normals(F.rows(), 3);
  std::vector<Eigen::RowVector3d> face_area_normals(F.rows());
  for (int face = 0; face < F.rows(); face++) {
    const Eigen::RowVector3d a = V.row(F(face, 0));
    const Eigen::RowVector3d b = V.row(F(face, 1));
    const Eigen::RowVector3d c = V.row(F(face, 2));
    const Eigen::RowVector3d area_normal = triangle_area_normal(a, b, c);
    const double length = area_normal.norm();
    if (length > 0.0)
      face_unit_normals.row(face) = area_normal / length;
    else
      face_unit_normals.row(face) = Eigen::RowVector3d(0, 0, 0);
    face_area_normals[face] = area_normal;
  }

  const double cos_threshold = std::cos(corner_threshold * PI / 180.0);

  for (int face = 0; face < F.rows(); face++) {
    for (int corner = 0; corner < 3; corner++) {
      const int vertex = F(face, corner);
      Eigen::RowVector3d sum(0, 0, 0);

      const std::vector<int>& incident_faces = vertex_to_faces[vertex];
      for (int neighbour_i = 0; neighbour_i < static_cast<int>(incident_faces.size()); neighbour_i++) {
        const int neighbor_face = incident_faces[neighbour_i];
        const double cos_angle = face_unit_normals.row(face).dot(face_unit_normals.row(neighbor_face));
        if (cos_angle >= cos_threshold) 
          sum += face_area_normals[neighbor_face];
      }

      const double length = sum.norm();
      if (length > 0.0)
        N.row(face * 3 + corner) = sum / length;
      else
        N.row(face * 3 + corner) = Eigen::RowVector3d(0, 0, 0);
    }
  }
  ////////////////////////////////////////////////////////////////////////////
}

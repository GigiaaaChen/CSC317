#include "sphere.h"
#include <iostream>
#include <cmath>
static constexpr double PI = 3.14159265358979323846;

void sphere(
  const int num_faces_u,
  const int num_faces_v,
  Eigen::MatrixXd & V,
  Eigen::MatrixXi & F,
  Eigen::MatrixXd & UV,
  Eigen::MatrixXi & UF,
  Eigen::MatrixXd & NV,
  Eigen::MatrixXi & NF)
{
  ////////////////////////////////////////////////////////////////////////////
  const int num_vertices_u = num_faces_u + 1;
  const int num_vertices_v = num_faces_v + 1;
  const int total_vertices = num_vertices_u * num_vertices_v;
  const int total_faces = num_faces_u * num_faces_v;

  V.resize(total_vertices, 3);
  UV.resize(total_vertices, 2);
  NV.resize(total_vertices, 3);
  F.resize(total_faces, 4);
  UF.resize(total_faces, 4);
  NF.resize(total_faces, 4);

  for (int v_idx = 0; v_idx < num_vertices_v; v_idx++) {
    double v = static_cast<double>(v_idx) / num_faces_v;
    double latitude = (v - 0.5) * PI;
    double cos_lat = std::cos(latitude);
    double sin_lat = std::sin(latitude);

    for (int u_idx = 0; u_idx < num_vertices_u; u_idx++) {
      double u = static_cast<double>(u_idx) / num_faces_u;
      double longitude = 2.0 * PI * u;
      double cos_lon = std::cos(longitude);
      double sin_lon = std::sin(longitude);

      int vertex_index = v_idx * num_vertices_u + u_idx;
      double x = cos_lat * cos_lon;
      double y = sin_lat;
      double z = cos_lat * sin_lon;

      V.row(vertex_index)  << x, y, z;
      NV.row(vertex_index) << x, y, z;
      UV.row(vertex_index) << u, v;
    }
  }

  int face_index = 0;
  for (int v_idx = 0; v_idx < num_faces_v; v_idx++) {
    for (int u_idx = 0; u_idx < num_faces_u; u_idx++) {
      int bottom_left  =  v_idx * num_vertices_u +  u_idx;
      int bottom_right =  v_idx * num_vertices_u + (u_idx + 1);
      int top_right = (v_idx + 1) * num_vertices_u + (u_idx + 1);
      int top_left = (v_idx + 1) * num_vertices_u +  u_idx;

      F.row(face_index)  << bottom_left, bottom_right, top_right, top_left;
      UF.row(face_index) << bottom_left, bottom_right, top_right, top_left;
      NF.row(face_index) << bottom_left, bottom_right, top_right, top_left;
      face_index++;
    }
  }
  ////////////////////////////////////////////////////////////////////////////
}

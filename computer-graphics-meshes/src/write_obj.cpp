#include "write_obj.h"
#include <fstream>
#include <cassert>
#include <iostream>

bool write_obj(
  const std::string & filename,
  const Eigen::MatrixXd & V,
  const Eigen::MatrixXi & F,
  const Eigen::MatrixXd & UV,
  const Eigen::MatrixXi & UF,
  const Eigen::MatrixXd & NV,
  const Eigen::MatrixXi & NF)
{
  assert((F.size() == 0 || F.cols() == 3 || F.cols() == 4) && "F must have 3 or 4 columns");
  ////////////////////////////////////////////////////////////////////////////
  std::ofstream pfile(filename);
  if (!pfile) {
    return false;
  }

  for (int i = 0; i < V.rows(); i++) {
    pfile << "v " << V(i,0) << " " << V(i,1) << " " << V(i,2) << "\n";
  }

  for (int i = 0; i < UV.rows(); i++) {
    pfile << "vt " << UV(i,0) << " " << UV(i,1) << "\n";
  }

  for (int i = 0; i < NV.rows(); i++) {
    pfile << "vn " << NV(i,0) << " " << NV(i,1) << " " << NV(i,2) << "\n";
  }

  if (F.size() > 0) {
    const int poly = F.cols();
    const bool has_uv = (UF.rows() == F.rows() && UF.cols() == poly && UV.rows() > 0);
    const bool has_nv = (NF.rows() == F.rows() && NF.cols() == poly && NV.rows() > 0);

    for (int f = 0; f < F.rows(); f++) {
      pfile << "f";
      for (int j = 0; j < poly; j++) {
        const int v_idx = F(f,j) + 1;
        if (has_uv && has_nv) {
          const int t_idx = UF(f,j) + 1;
          const int n_idx = NF(f,j) + 1;
          pfile << " " << v_idx << "/" << t_idx << "/" << n_idx;
        } else if (has_uv) {
          const int t_idx = UF(f,j) + 1;
          pfile << " " << v_idx << "/" << t_idx;
        } else if (has_nv) {
          const int n_idx = NF(f,j) + 1;
          pfile << " " << v_idx << "//" << n_idx;
        } else {
          pfile << " " << v_idx;
        }
      }
      pfile << "\n";
    }
  }

  pfile.close();
  return pfile.good();
  ////////////////////////////////////////////////////////////////////////////
}

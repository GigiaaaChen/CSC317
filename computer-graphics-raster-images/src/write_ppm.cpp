#include "write_ppm.h"
#include <fstream>
#include <cassert>
#include <iostream>
#include <algorithm>

bool write_ppm(
  const std::string & pfile,   
  const std::vector<unsigned char> & data,
  const int width,
  const int height,
  const int num_channels)
{
  assert(
    (num_channels == 3 || num_channels ==1 ) &&
    ".ppm only supports RGB or grayscale images");
  ////////////////////////////////////////////////////////////////////////////
  assert((num_channels == 1 || num_channels == 3) && ".ppm only supports RGB or grayscale images");

  std::ofstream ofs(pfile); 
  if (!ofs.is_open()) {
    return false;
  }

  if (num_channels == 3) {
    ofs << "P3\n"; //RGB
  } else { 
    ofs << "P2\n"; //Grey
  }
  ofs << width << " " << height << "\n";
  ofs << 255 << "\n";

  if (num_channels == 3) {
    for (int i = 0; i < height; i++) {           
      for (int j = 0; j < width; j++) {          
        int index = (i * width + j) * 3;           
        int r = data[index + 0];
        int g = data[index + 1];
        int b = data[index + 2];
        ofs << r << " " << g << " " << b << "\n";
      }
    }
  } else {
    for (int i = 0; i < height; i++) {           
      for (int j = 0; j < width; j++) {         
        int index = (i * width + j);
        int v = data[index];
        ofs << v << "\n";
      }
    }
  }

  ofs.close();
  return ofs.good();
}

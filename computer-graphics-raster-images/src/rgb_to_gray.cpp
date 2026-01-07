#include "rgb_to_gray.h"
#include <cmath>  // for floor if you want

void rgb_to_gray(
  const std::vector<unsigned char> & rgb,
  const int width,
  const int height,
  std::vector<unsigned char> & gray)
{
  gray.resize(width * height);
  ////////////////////////////////////////////////////////////////////////////

  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      int index = (i * width + j) * 3;

      double R = rgb[index + 0];
      double G = rgb[index + 1];
      double B = rgb[index + 2];

      double gray_temp = 0.2126 * R + 0.7152 * G + 0.0722 * B;

      int round_to_int = (int)gray_temp;

      // [0, 255]
      if (round_to_int < 0)   round_to_int = 0;
      if (round_to_int > 255) round_to_int = 255;

      gray[i * width + j] = (unsigned char)round_to_int;
    }
  }
}

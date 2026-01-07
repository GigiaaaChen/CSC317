#include "demosaic.h"

void demosaic(
  const std::vector<unsigned char> & bayer,
  const int & width,
  const int & height,
  std::vector<unsigned char> & rgb)
{
  rgb.resize(width * height * 3);
  ////////////////////////////////////////////////////////////////////////////

  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {

      //GBRG
      char pixel_colour;
      if (i % 2 == 0 && j % 2 == 0) {
        pixel_colour = 'G'; 
      } else if (i % 2 == 0 && j % 2 == 1) {
        pixel_colour = 'B'; 
      } else if (i % 2 == 1 && j % 2 == 0) {
        pixel_colour = 'R'; 
      } else {
        pixel_colour = 'G'; 
      }

      unsigned char target = bayer[i * width + j];

      int red = 0;
      int green = 0;
      int blue = 0;
      //combine neighbours
      int redSum = 0, redCount = 0;
      int greenSum = 0, greenCount = 0;
      int blueSum = 0, blueCount = 0;

      char neighbor_colour;

      if (pixel_colour == 'R') {
        red = target;
      } else if (pixel_colour == 'G') {
        green = target;
      } else if (pixel_colour == 'B') {
        blue = target;
      }

      //move up, maintain or down
      for (int row = -1; row <= 1; row++) {
        for (int col = -1; col <= 1; col++) {
          if (row == 0 && col == 0) {
            continue; 
          }

          int neighborRow = i + row;
          int neighborCol = j + col;

          if (neighborRow >= 0 && neighborRow < height &&
              neighborCol >= 0 && neighborCol < width) {

            if (neighborRow % 2 == 0 && neighborCol % 2 == 0) {
              neighbor_colour = 'G';
            } else if (neighborRow % 2 == 0 && neighborCol % 2 == 1) {
              neighbor_colour = 'B';
            } else if (neighborRow % 2 == 1 && neighborCol % 2 == 0) {
              neighbor_colour = 'R';
            } else {
              neighbor_colour = 'G';
            }

            unsigned char neighbor_value = bayer[neighborRow * width + neighborCol];

            if (neighbor_colour == 'R') {
              redSum += (int)neighbor_value;
              redCount++;
            } else if (neighbor_colour == 'G') {
              greenSum += (int)neighbor_value;
              greenCount++;
            } else if (neighbor_colour == 'B') {
              blueSum += (int)neighbor_value;
              blueCount++;
            }
          }
        }
      }

      if (pixel_colour != 'R') {
        if (redCount > 0) {
          red = redSum / redCount;
        } else {
          red = target; 
        }
      }
      if (pixel_colour != 'G') {
        if (greenCount > 0) {
          green = greenSum / greenCount;
        } else {
          green = target;
        }
      }
      if (pixel_colour != 'B') {
        if (blueCount > 0) {
          blue = blueSum / blueCount;
        } else {
          blue = target;
        }
      }

      int rgb_Index = (i * width + j) * 3;
      rgb[rgb_Index + 0] = (unsigned char)red;
      rgb[rgb_Index + 1] = (unsigned char)green;
      rgb[rgb_Index + 2] = (unsigned char)blue;
    }
  }
}

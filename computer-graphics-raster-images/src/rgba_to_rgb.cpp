#include "rgba_to_rgb.h"

void rgba_to_rgb(
  const std::vector<unsigned char> & rgba,
  const int & width,
  const int & height,
  std::vector<unsigned char> & rgb)
{
  rgb.resize(width * height * 3);
    ////////////////////////////////////////////////////////////////////////////

  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      //get pixel position
      int source = (y * width + x) * 4; 
      int dest = (y * width + x) * 3; 

      rgb[dest + 0] = rgba[source + 0]; // Red
      rgb[dest + 1] = rgba[source + 1]; // Green
      rgb[dest + 2] = rgba[source + 2]; // Blue
    }
  }
}

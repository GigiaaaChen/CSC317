#include "hsv_to_rgb.h"
#include <cmath>

void hsv_to_rgb(
  const double h,
  const double s,
  const double v,
  double & r,
  double & g,
  double & b)
{
  ////////////////////////////////////////////////////////////////////////////
  if (s <= 0.0) {
    r = v;
    g = v;
    b = v;
    return;
  }

  double hue = h;
  if (hue < 0.0) {
    hue += 360.0;
  }
  if (hue >= 360.0) {
    hue -= 360.0;
  }

  double sector = hue / 60.0;
  int sectorNum = static_cast<int>(sector);
  double fraction = sector - sectorNum;

  double x = v * (1.0 - s);
  double y = v * (1.0 - s * fraction);
  double z = v * (1.0 - s * (1.0 - fraction));

  // Assign based on sector
  if (sectorNum == 0) {
    r = v; g = z; b = x;
  }
  else if (sectorNum == 1) {
    r = y; g = v; b = x;
  }
  else if (sectorNum == 2) {
    r = x; g = v; b = z;
  }
  else if (sectorNum == 3) {
    r = x; g = y; b = v;
  }
  else if (sectorNum == 4) {
    r = z; g = x; b = v;
  }
  else {
    r = v; g = x; b = y;
  }
  ////////////////////////////////////////////////////////////////////////////
}

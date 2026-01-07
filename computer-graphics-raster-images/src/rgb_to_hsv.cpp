#include "rgb_to_hsv.h"
#include <cmath>  
#include <algorithm>

void rgb_to_hsv(
  const double r,
  const double g,
  const double b,
  double & h,
  double & s,
  double & v)
{
  ////////////////////////////////////////////////////////////////////////////
  double maxC = std::max(r, std::max(g, b));
  double minC = std::min(r, std::min(g, b));

  double delta = maxC - minC;
  v = maxC;

  if (maxC <= 0.0) {
    s = 0.0;
    h = 0.0; 
    return;
  }

  if (delta <= 0.0) {
    s = 0.0;
    h = 0.0;
    return;
  } else {
    s = delta / maxC;
  }

  double Degrees = 0.0;
  if (maxC == r) {
    Degrees = 60.0 * ((g - b) / delta);
  } else if (maxC == g) {
    Degrees = 60.0 * ((b - r) / delta + 2.0);
  } else { 
    Degrees = 60.0 * ((r - g) / delta + 4.0);
  }

  if (Degrees < 0.0) {
    Degrees += 360.0;
  }
  if (Degrees >= 360.0) {
    Degrees -= 360.0;
  }

  h = Degrees;
  ////////////////////////////////////////////////////////////////////////////
}

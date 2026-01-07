#include "viewing_ray.h"

void viewing_ray(
  const Camera & camera,
  //the origin is in the top-left, i is a row index, and j is a column index
  //   i  pixel row index
  //   j  pixel column index
  const int i,      
  const int j,      
  const int width,  
  const int height, 
  Ray & ray)
{
  ////////////////////////////////////////////////////////////////////////////

  // Pixel counts and physical image-plane size
  const double nx = static_cast<double>(width);
  const double ny = static_cast<double>(height);
  const double W  = camera.width;   
  const double H  = camera.height;  

  const double u = ((j + 0.5) - 0.5 * nx) *  (W / nx);

  const double v = (0.5 * ny - (i + 0.5)) * (H / ny);
  
  //Eye point
  ray.origin = camera.e;
  //s-e = center + uu + vv - e = (e - dw) + uu + vv - e
  //s-e = -dw + uu + vv
  ray.direction = (camera.d * -camera.w) + (u * camera.u) + (v * camera.v);
  ////////////////////////////////////////////////////////////////////////////
}

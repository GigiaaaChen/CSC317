#include "desaturate.h"
#include "hsv_to_rgb.h"
#include "rgb_to_hsv.h"

void desaturate(
  const std::vector<unsigned char> & rgb,
  const int width,
  const int height,
  const double factor,
  std::vector<unsigned char> & desaturated)
{
  desaturated.resize(rgb.size());
  ////////////////////////////////////////////////////////////////////////////

  for (int row = 0; row < height; row++) {
    for (int col = 0; col < width; col++) {
      int pixelPosition = (row * width + col) * 3;

      double red   = rgb[pixelPosition    ] / 255.0;
      double green = rgb[pixelPosition + 1] / 255.0;
      double blue  = rgb[pixelPosition + 2] / 255.0;

      double hue, saturation, value;
      rgb_to_hsv(red, green, blue, hue, saturation, value);

      saturation = saturation * (1.0 - factor);

      double Norm_Red, Norm_Green, Norm_Blue;
      hsv_to_rgb(hue, saturation, value, Norm_Red, Norm_Green, Norm_Blue);

      int red_255   = (int)(Norm_Red   * 255.0);
      int green_255 = (int)(Norm_Green * 255.0);
      int blue_255  = (int)(Norm_Blue  * 255.0);

      if (red_255 < 0) red_255 = 0; if (red_255 > 255) red_255 = 255;
      if (green_255 < 0) green_255 = 0; if (green_255 > 255) green_255 = 255;
      if (blue_255 < 0) blue_255 = 0; if (blue_255 > 255) blue_255 = 255;

      desaturated[pixelPosition    ] = (unsigned char)red_255;
      desaturated[pixelPosition + 1] = (unsigned char)green_255;
      desaturated[pixelPosition + 2] = (unsigned char)blue_255;
    }
  }

  ////////////////////////////////////////////////////////////////////////////
}

#include "hue_shift.h"
#include "hsv_to_rgb.h"
#include "rgb_to_hsv.h"

void hue_shift(
  const std::vector<unsigned char> & rgb,
  const int width,
  const int height,
  const double shift,
  std::vector<unsigned char> & shifted)
{
  shifted.resize(rgb.size());
  ////////////////////////////////////////////////////////////////////////////

  for (int row = 0; row < height; row++) {
    for (int col = 0; col < width; col++) {
      int pixelPosition = (row * width + col) * 3;

      double red   = rgb[pixelPosition    ] / 255.0;
      double green = rgb[pixelPosition + 1] / 255.0;
      double blue  = rgb[pixelPosition + 2] / 255.0;

      double hue, saturation, value;
      rgb_to_hsv(red, green, blue, hue, saturation, value);

      hue = hue + shift;

      if (hue < 0.0) {
        hue = hue + 360.0;
      }
      if (hue >= 360.0) {
        hue = hue - 360.0;
      }

      double normRed, normGreen, normBlue;
      hsv_to_rgb(hue, saturation, value, normRed, normGreen, normBlue);

      int Red_255   = static_cast<int>(normRed   * 255.0);
      int Green_255 = static_cast<int>(normGreen * 255.0);
      int Blue_255  = static_cast<int>(normBlue  * 255.0);

      if (Red_255 < 0) Red_255 = 0;
      if (Red_255 > 255) Red_255 = 255;
      if (Green_255 < 0) Green_255 = 0;
      if (Green_255 > 255) Green_255 = 255;
      if (Blue_255 < 0) Blue_255 = 0;
      if (Blue_255 > 255) Blue_255 = 255;

      shifted[pixelPosition    ] = static_cast<unsigned char>(Red_255);
      shifted[pixelPosition + 1] = static_cast<unsigned char>(Green_255);
      shifted[pixelPosition + 2] = static_cast<unsigned char>(Blue_255);
    }
  }

  ////////////////////////////////////////////////////////////////////////////
}

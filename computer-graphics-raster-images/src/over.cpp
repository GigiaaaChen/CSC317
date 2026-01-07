#include "over.h"

void over(
  const std::vector<unsigned char> & A,
  const std::vector<unsigned char> & B,
  const int & width,
  const int & height,
  std::vector<unsigned char> & C)
{
  C.resize(A.size());

  ////////////////////////////////////////////////////////////////////////////

  for (int row = 0; row < height; ++row) {
    for (int col = 0; col < width; ++col) {
      int pixelPosition = (row * width + col) * 4;

      double sourceRed   = A[pixelPosition    ] / 255.0;
      double sourceGreen = A[pixelPosition + 1] / 255.0;
      double sourceBlue  = A[pixelPosition + 2] / 255.0;
      double sourceAlpha = A[pixelPosition + 3] / 255.0;

      double destRed   = B[pixelPosition    ] / 255.0;
      double destGreen = B[pixelPosition + 1] / 255.0;
      double destBlue  = B[pixelPosition + 2] / 255.0;
      double destAlpha = B[pixelPosition + 3] / 255.0;

      double outAlpha = sourceAlpha + destAlpha * (1 - sourceAlpha);

      double outRed = 0.0, outGreen = 0.0, outBlue = 0.0;
      if (outAlpha > 0) {
        outRed   = (sourceRed   * sourceAlpha + destRed   * destAlpha * (1 - sourceAlpha)) / outAlpha;
        outGreen = (sourceGreen * sourceAlpha + destGreen * destAlpha * (1 - sourceAlpha)) / outAlpha;
        outBlue  = (sourceBlue  * sourceAlpha + destBlue  * destAlpha * (1 - sourceAlpha)) / outAlpha;
      }

      C[pixelPosition    ] = (unsigned char)(outRed   * 255);
      C[pixelPosition + 1] = (unsigned char)(outGreen * 255);
      C[pixelPosition + 2] = (unsigned char)(outBlue  * 255);
      C[pixelPosition + 3] = (unsigned char)(outAlpha * 255);
    }
  }

  ////////////////////////////////////////////////////////////////////////////
}

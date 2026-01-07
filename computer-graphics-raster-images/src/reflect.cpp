#include "reflect.h"

void reflect(
  const std::vector<unsigned char> & input,
  const int width,
  const int height,
  const int num_channels,
  std::vector<unsigned char> & reflected)
{
  reflected.resize(width * height * num_channels);
  ////////////////////////////////////////////////////////////////////////////

  for (int i = 0; i < height; i++) {          
    for (int j = 0; j < width; j++) { 
      //the pixel getting copied       
      const int position = width - 1 - j;        
      //index of prev position
      const int in_value = (i * width + position) * num_channels;
      //index of output position
      const int out_value = (i * width + j)     * num_channels;
      //handle channels
      for (int k = 0; k < num_channels; k++) {
        reflected[out_value + k] = input[in_value + k];
      }
    }
  }
}

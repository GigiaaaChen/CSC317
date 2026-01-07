#include "rotate.h"

void rotate(
  const std::vector<unsigned char> & input,
  const int width,
  const int height,
  const int num_channels,
  std::vector<unsigned char> & rotated)
{
  rotated.resize(width * height * num_channels);
  ////////////////////////////////////////////////////////////////////////////
  
  // Height*Width --> Width*Height
  for (int new_height = 0; new_height < width; new_height++) {      // new rows
    for (int new_width = 0; new_width < height; new_width++) {      // new cols
      //index of rotated 
      int output_index = (new_height * height + new_width) * num_channels;

      int old_width  = (width - 1) - new_height;  
      int old_height = new_width;              
      //index of original
      int input_index = (old_height * width + old_width) * num_channels;

      //handle channels
      for (int i = 0; i < num_channels; i++) {
        rotated[output_index + i] = input[input_index + i];
      }
    }
  }
}

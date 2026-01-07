#include "simulate_bayer_mosaic.h"
#include <vector>

void simulate_bayer_mosaic(
    const std::vector<unsigned char> &rgb,
    const int &width,
    const int &height,
    std::vector<unsigned char> &bayer)
{
    bayer.resize(width * height);
    ////////////////////////////////////////////////////////////////////////////

    //GBRG
    for (int i = 0; i < height; i++) {      
        for (int j = 0; j < width; j++) {      
            int index = (i * width + j) * 3;
            unsigned char R = rgb[index + 0];
            unsigned char G = rgb[index + 1];
            unsigned char B = rgb[index + 2];
            unsigned char colour;

            if (i % 2 == 0 && j % 2 == 0) {
                colour = G;   
            } else if (i % 2 == 0 && j % 2 == 1) {
                colour = B; 
            } else if (i % 2 == 1 && j % 2 == 0) {
                colour = R;   
            } else {
                colour = G;  
            }

            bayer[i * width + j] = colour;
        }
    }
}

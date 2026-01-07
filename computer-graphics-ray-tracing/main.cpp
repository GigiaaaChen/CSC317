#include "Object.h"
#include "Camera.h"
#include "Light.h"
#include "read_json.h"
#include "write_ppm.h"
#include "raycolor.h"
#include <Eigen/Core>
#include <vector>
#include <iostream>
#include <memory>
#include <limits>
#include <functional>

int main(int argc, char * argv[])
{
  Camera camera;
  std::vector< std::shared_ptr<Object> > objects;
  std::vector< std::shared_ptr<Light> > lights;

  read_json(
    argc<=1?"../data/sphere-and-plane.json":argv[1],
    camera,
    objects,
    lights);

  int width =  640;
  int height = 360;
  std::vector<unsigned char> rgb_image(3*width*height);

  auto make_ray = [&](double i_center, double j_center, Ray & ray)
  {
    const double nx = static_cast<double>(width);
    const double ny = static_cast<double>(height);
    const double W  = camera.width;
    const double H  = camera.height;

    const double u = (j_center - 0.5 * nx) * (W / nx);
    const double v = (0.5 * ny - i_center) * (H / ny);

    ray.origin = camera.e;
    ray.direction = (camera.d * -camera.w) + (u * camera.u) + (v * camera.v);
  };

  const int spp_side = 2;
  const int spp = spp_side * spp_side;

  for(unsigned i=0; i<height; ++i) 
  {
    for(unsigned j=0; j<width; ++j)
    {
      Eigen::Vector3d rgb(0,0,0);

      for (int si = 0; si < spp_side; ++si)
      {
        for (int sj = 0; sj < spp_side; ++sj)
        {
          double i_center = i + (si + 0.5) / static_cast<double>(spp_side);
          double j_center = j + (sj + 0.5) / static_cast<double>(spp_side);

          Ray ray;
          make_ray(i_center, j_center, ray);

          Eigen::Vector3d sample_rgb(0,0,0);
          raycolor(ray,1.0,objects,lights,0,sample_rgb);
          rgb += sample_rgb;
        }
      }

      rgb /= static_cast<double>(spp);

      auto clamp = [](double s){ return std::max(std::min(s,1.0),0.0);};
      rgb_image[0+3*(j+width*i)] = 255.0*clamp(rgb(0));
      rgb_image[1+3*(j+width*i)] = 255.0*clamp(rgb(1));
      rgb_image[2+3*(j+width*i)] = 255.0*clamp(rgb(2));
    }
  }

  write_ppm("rgb.ppm",rgb_image,width,height,3);
}

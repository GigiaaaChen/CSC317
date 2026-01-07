// Given a 3d position as a seed, compute an even smoother procedural noise
// value. "Improving Noise" [Perlin 2002].
//
// Inputs:
//   st  3D seed
// Values between  -½ and ½ ?
//
// expects: random_direction, improved_smooth_step
float improved_perlin_noise(vec3 st) 
{
  /////////////////////////////////////////////////////////////////////////////
  vec3 cell_origin = floor(st);
  vec3 local_pos = fract(st);
  vec3 smooth_pos = improved_smooth_step(local_pos);

  vec3 p000 = cell_origin + vec3(0.0, 0.0, 0.0);
  vec3 p100 = cell_origin + vec3(1.0, 0.0, 0.0);
  vec3 p010 = cell_origin + vec3(0.0, 1.0, 0.0);
  vec3 p110 = cell_origin + vec3(1.0, 1.0, 0.0);
  vec3 p001 = cell_origin + vec3(0.0, 0.0, 1.0);
  vec3 p101 = cell_origin + vec3(1.0, 0.0, 1.0);
  vec3 p011 = cell_origin + vec3(0.0, 1.0, 1.0);
  vec3 p111 = cell_origin + vec3(1.0, 1.0, 1.0);

  float g000 = dot(random_direction(p000), st - p000);
  float g100 = dot(random_direction(p100), st - p100);
  float g010 = dot(random_direction(p010), st - p010);
  float g110 = dot(random_direction(p110), st - p110);
  float g001 = dot(random_direction(p001), st - p001);
  float g101 = dot(random_direction(p101), st - p101);
  float g011 = dot(random_direction(p011), st - p011);
  float g111 = dot(random_direction(p111), st - p111);

  float x00 = mix(g000, g100, smooth_pos.x);
  float x10 = mix(g010, g110, smooth_pos.x);
  float x01 = mix(g001, g101, smooth_pos.x);
  float x11 = mix(g011, g111, smooth_pos.x);

  float y0 = mix(x00, x10, smooth_pos.y);
  float y1 = mix(x01, x11, smooth_pos.y);

  float noise_value = mix(y0, y1, smooth_pos.z);
  return noise_value / sqrt(3.0);
  /////////////////////////////////////////////////////////////////////////////
}

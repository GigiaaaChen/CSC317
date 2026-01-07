// Create a bumpy surface by using procedural noise to generate a height (
// displacement in normal direction).
//
// Inputs:
//   is_moon  whether we're looking at the moon or centre planet
//   s  3D position of seed for noise generation
// Returns elevation adjust along normal (values between -0.1 and 0.1 are
//   reasonable).
float bump_height(bool is_moon, vec3 s)
{
  /////////////////////////////////////////////////////////////////////////////
  vec3 u = sin(M_PI * s);

  if (is_moon) {
    const float f0 = 1.0, f1 = 2.3, f2 = 3.2;
    const float amp = 0.04, sharp = 10.0;

    float a = improved_perlin_noise(f0 * u);
    float b = improved_perlin_noise(f1 * u);
    float t = improved_perlin_noise(f2 * u);
    float blend = a * (1.0 - t) + b * t;

    return amp * smooth_heaviside(blend, sharp);
  } else {
    const float f0 = 1.0, f1 = 2.8, f2 = 5.0;
    const float amp = 0.05, sharp = 20.0;

    float a = improved_perlin_noise(f0 * u);
    float b = improved_perlin_noise(f1 * u);
    float t = improved_perlin_noise(f2 * u);
    float blend = a * (1.0 - t) + b * t;

    return amp * smooth_heaviside(blend, sharp);
  }
  /////////////////////////////////////////////////////////////////////////////
}


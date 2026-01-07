// Set the pixel color using Blinn-Phong shading (e.g., with constant blue and
// gray material color) with a bumpy texture.
// 
// Uniforms:
uniform mat4 view;
uniform mat4 proj;
uniform float animation_seconds;
uniform bool is_moon;
// Inputs:
//                     linearly interpolated from tessellation evaluation shader
//                     output
in vec3 sphere_fs_in;
in vec3 normal_fs_in;
in vec4 pos_fs_in; 
in vec4 view_pos_fs_in; 
// Outputs:
//               rgb color of this pixel
out vec3 color;
// expects: model, blinn_phong, bump_height, bump_position,
// improved_perlin_noise, tangent
void main()
{
  /////////////////////////////////////////////////////////////////////////////
  float theta = mod(animation_seconds, 8.0) * 2.0 * M_PI / 8.0;

  mat4 light_translate = mat4(
    1, 0, 0, 0,
    0, 1, 0, 0,
    0, 0, 1, 0,
    6, 6, 0, 1);

  mat4 light_rotate = mat4(
    cos(theta), 0, sin(theta), 0,
    0, 1, 0, 0,
    -sin(theta), 0, cos(theta), 0,
    0, 0, 0, 1);

  vec4 light = view * light_rotate * light_translate * vec4(0.0, 0.0, 0.0, 1.0);

  vec3 T, B;
  tangent(normalize(sphere_fs_in), T, B);

  float eps = 0.0001;
  vec3 Pc = bump_position(is_moon, sphere_fs_in);
  vec3 Pt = bump_position(is_moon, sphere_fs_in + eps * T);
  vec3 Pb = bump_position(is_moon, sphere_fs_in + eps * B);

  vec3 perceived_n = normalize(cross(Pt - Pc, Pb - Pc));
  float d = dot(sphere_fs_in, perceived_n);
  perceived_n = perceived_n * (mix(-1.0, 1.0, step(0.0, d)));

  mat3 normal_matrix = transpose(inverse(mat3(view * model(is_moon, animation_seconds))));
  vec3 Nb = normalize(normal_matrix * perceived_n);

  vec3 V = normalize(-view_pos_fs_in.xyz);
  vec3 L = normalize(light.xyz - view_pos_fs_in.xyz);

  float m = float(is_moon);

  vec3 ka_moon = vec3(0.01, 0.01, 0.01);
  vec3 kd_moon = vec3(0.5, 0.5, 0.5);
  vec3 ks_moon = vec3(0.9);
  float p_moon = 2000.0;

  vec3 ka_planet = vec3(0.01, 0.02, 0.05);
  vec3 kd_planet = vec3(0.25, 0.35, 0.85);
  vec3 ks_planet = vec3(0.9);
  float p_planet = 1000.0;

  vec3 ka = mix(ka_planet, ka_moon, m);
  vec3 kd = mix(kd_planet, kd_moon, m);
  vec3 ks = mix(ks_planet, ks_moon, m);
  float p = mix(p_planet, p_moon, m);

  color = blinn_phong(ka, kd, ks, p, Nb, V, L);
  /////////////////////////////////////////////////////////////////////////////
}

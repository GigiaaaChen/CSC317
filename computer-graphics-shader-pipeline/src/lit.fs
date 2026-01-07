// Add (hard code) an orbiting (point or directional) light to the scene. Light
// the scene using the Blinn-Phong Lighting Model.
//
// Uniforms:
uniform mat4 view;
uniform mat4 proj;
uniform float animation_seconds;
uniform bool is_moon;
// Inputs:
in vec3 sphere_fs_in;
in vec3 normal_fs_in;
in vec4 pos_fs_in; 
in vec4 view_pos_fs_in; 
// Outputs:
out vec3 color;
// expects: PI, blinn_phong
void main()
{
  /////////////////////////////////////////////////////////////////////////////
  float theta = fract(animation_seconds / 8.0) * (2.0 * M_PI);

  mat4 R = mat4(
      cos(theta), 0.0, sin(theta), 0.0,
      0.0,        1.0, 0.0,        0.0,
    -sin(theta), 0.0, cos(theta), 0.0,
      0.0,        0.0, 0.0,        1.0);

  mat4 T = mat4(
      1.0, 0.0, 0.0, 0.0,
      0.0, 1.0, 0.0, 0.0,
      0.0, 0.0, 1.0, 0.0,
      6.0, 5.95, 0.0, 1.0);

  mat4 M = view * (R * T);
  vec3 light_pos = (M * vec4(0.0, 0.0, 0.0, 1.0)).xyz;

  vec3 ka, kd, ks;
  float p;

  if (is_moon) {
    ka = vec3(0.012, 0.012, 0.012);
    ks = vec3(0.85, 0.85, 0.85);
    kd = vec3(0.42, 0.42, 0.42);
    p = 400.0;
  } else {
    ka = vec3(0.012, 0.022, 0.052);
    ks = vec3(0.85, 0.85, 0.85);
    kd = vec3(0.16, 0.26, 0.78);
    p = 400.0;
  }

  vec3 n = normalize(normal_fs_in);
  vec3 v = normalize(-view_pos_fs_in.xyz);
  vec3 l = normalize(light_pos - view_pos_fs_in.xyz);

  color = blinn_phong(ka, kd, ks, p, n, v, l);
  /////////////////////////////////////////////////////////////////////////////
}

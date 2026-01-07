// Generate a procedural planet and orbiting moon. Use layers of (improved)
// Perlin noise to generate planetary features such as vegetation, gaseous
// clouds, mountains, valleys, ice caps, rivers, oceans. Don't forget about the
// moon. Use `animation_seconds` in your noise input to create (periodic)
// temporal effects.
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
// expects: model, blinn_phong, bump_height, bump_position,
// improved_perlin_noise, tangent
void main()
{
  /////////////////////////////////////////////////////////////////////////////
  float theta = mod(animation_seconds, 8.0) * 2.0 * M_PI / 8.0;

  mat4 T_light = mat4(
    1, 0, 0, 0,
    0, 1, 0, 0,
    0, 0, 1, 0,
    6, 6, 0, 1);
  mat4 R_light = mat4(
    cos(theta), 0, sin(theta), 0,
    0, 1, 0, 0,
    -sin(theta), 0, cos(theta), 0,
    0, 0, 0, 1);
  vec4 light_pos_view4 = view * R_light * T_light * vec4(0.0, 0.0, 0.0, 1.0);

  vec3 s = normalize(sphere_fs_in);
  vec3 Tt, Bt;
  tangent(s, Tt, Bt);

  float eps = 1e-4;
  vec3 Pc = bump_position(is_moon, sphere_fs_in);
  vec3 Pt = bump_position(is_moon, sphere_fs_in + Tt * eps);
  vec3 Pb = bump_position(is_moon, sphere_fs_in + Bt * eps);
  vec3 dBu = (Pt - Pc) / eps;
  vec3 dBv = (Pb - Pc) / eps;
  vec3 Nb = normalize(cross(dBu, dBv));
  if (dot(sphere_fs_in, Nb) < 0.0) Nb = -Nb;
  Nb = normalize(transpose(inverse(mat3(view * model(is_moon, animation_seconds)))) * Nb);

  float height = 30.0 * bump_height(is_moon, sphere_fs_in);

  vec3 ka, ks, kd;
  float p;
  vec3 N, V, L;
  
  if (is_moon) {
    ka = vec3(0.05);
    kd = vec3(0.6);
    ks = vec3(0.7);
    p = 200.0;

  } else {
    float t = animation_seconds;
    vec3 flow = vec3(0.22*t, 0.13*t, 0.09*t);

    float base   = improved_perlin_noise(s*1.9 + vec3(0.0,0.10*t,0.0));
    float detail = improved_perlin_noise(s*6.5 - flow);
    float h = 0.55*base + 0.45*detail;
    h += 0.02 * height;

    float ocean = smoothstep(0.08, -0.06, h);
    float shore_mix = smoothstep(-0.03, 0.06, h) * (1.0 - ocean);

    vec3 deep_ocean = vec3(0.03,0.08,0.30);
    vec3 shallow = vec3(0.12,0.48,0.86);
    vec3 land_lo = vec3(0.14,0.22,0.12);
    vec3 land_hi = vec3(0.22,0.56,0.24);

    vec3 ocean_col = mix(deep_ocean, shallow, shore_mix);
    vec3 land_col  = mix(land_lo, land_hi, smoothstep(-0.02,0.22,h));
    vec3 base_col  = mix(land_col, ocean_col, ocean);

    vec3 cloud_shape = vec3(1.0, 6.0, 1.0);
    float cloud_seed = 0.01 * sin(M_PI * t * 0.6);
    vec3 cloud_rot = (rotate_about_y(mod(t, 8.0) * 2.0*M_PI / 8.0) * vec4(s, 1.0)).xyz; 
    float cloud_noise = improved_perlin_noise((1.45 + cloud_seed) * (cloud_shape * cloud_rot));
    float pulse = 0.5 + 0.5*sin(2.0*M_PI*(t/14.0)); 
    pulse = smoothstep(0.25, 0.75, pulse);
    float pole_mask = 1.0 - smoothstep(0.80, 0.98, abs(s.y));
    float clouds = smoothstep(0.64, 0.82, cloud_noise) * pulse * pole_mask;

    vec3 albedo = mix(base_col, vec3(1.0), 0.45*clouds);

    ka = 0.07*albedo;
    kd = albedo;
    ks = (mix(vec3(0.30), vec3(0.70), ocean) + 0.20*clouds) * mix(0.15, 1.0, pole_mask);
    p  = mix(mix(64.0, 192.0, ocean) + 32.0*clouds, 32.0, 1.0 - pole_mask);
  }

  N = normalize(Nb);
  V = -normalize(view_pos_fs_in.xyz);
  L = normalize(light_pos_view4.xyz - view_pos_fs_in.xyz);

  color = blinn_phong(ka, kd, ks, p, N, V, L);
  
  if (!is_moon) {
    vec3 cloud_shape = vec3(1.0, 6.0, 1.0);
    float cloud_seed = 0.01 * sin(M_PI * animation_seconds * 0.6); 
    vec3 cloud_rotation = (rotate_about_y(mod(animation_seconds, 8.0) * 2.0*M_PI / 8.0) * vec4(sphere_fs_in, 1)).xyz; 
    float cloud_noise = improved_perlin_noise((1.45 + cloud_seed) * cloud_shape * cloud_rotation);
    float pole_mask = 1.0 - smoothstep(0.80, 0.98, abs(normalize(sphere_fs_in).y));

    if (cloud_noise * pole_mask > 0.01) {
      ka = vec3(0.1) * cloud_noise * pole_mask;
      kd = vec3(1.0) * cloud_noise * pole_mask;
      ks = vec3(0.0);

      vec3 n_add = normalize(normal_fs_in);
      vec3 cloud_color = blinn_phong(ka, kd, ks, p, n_add, V, L);
      color += 3.0 * pole_mask * cloud_color;
    }
  }

  /////////////////////////////////////////////////////////////////////////////
}

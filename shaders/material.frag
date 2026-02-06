layout (location = 0) out vec4 fragColor;

in VS_OUT {
  vec2 uv;
  vec3 vTangent;
  vec3 vNormal;
  vec4 mvPosition;
} fs_in;

uniform sampler2D tDiffuse;
uniform sampler2D tNormal;
uniform sampler2D tARM;
uniform sampler2D tEmission;

uniform bool useDiffuseTexture;
uniform bool useNormalTexture;
uniform bool useARMTexture;
uniform bool useEmissionTexture;

uniform mat4 view; // For view-space light

struct DirectionalLight {
  vec3 dir;
  float intensity;
};

const float PI = 3.141592;
const float INV_PI = 1.0 / PI;

const vec3 AMBIENT = vec3(0.05 * 0.4);
const vec3 NO_DIFFUSE = vec3(0.75, 0.35, 0.35);

const float IOR = 1.5;
const vec3 F0_dielectric_base = vec3(pow(IOR - 1.0, 2.0) / pow(IOR + 1.0, 2.0));

const int N_LIGHT = 3;

DirectionalLight[N_LIGHT] lights = {
  {normalize(vec3(0) - vec3( 30, -45, 45)), 2.0},
  {normalize(vec3(0) - vec3(-30,  50, 40)), 1.0},
  {normalize(vec3(0) - vec3(-43, -39, 44)), 1.0}
};

// Convert to view-space
void prepareLights() {
  for (int i = 0; i < N_LIGHT; i++) {
    lights[i].dir = normalize(mat3(view) * lights[i].dir);
    lights[i].intensity = max(lights[i].intensity, 0.0);
  }
}

vec3 getDiffuse() {
  return useDiffuseTexture ? texture(tDiffuse, fs_in.uv).rgb : NO_DIFFUSE;
}

vec3 getNormal() {
  if (useNormalTexture) {
    vec3 T = normalize(fs_in.vTangent);
    vec3 N = normalize(fs_in.vNormal);
    T = normalize(T - dot(T, N) * N);

    mat3 TBN = mat3(T, cross(T, N), N);

    return normalize(TBN * (texture(tNormal, fs_in.uv).rgb * 2.0 - 1.0));
  }

  return fs_in.vNormal;
}

vec3 getARM() {
  return useARMTexture ? texture(tARM, fs_in.uv).rgb : vec3(1, 0.5, 0);
}

vec3 getEmission() {
  return useEmissionTexture ? texture(tEmission, fs_in.uv).rgb : vec3(0);
}

vec3 F_Schlick(float cosTheta, vec3 F0) {
  return F0 + (1.0 - F0) * pow(1.0 - cosTheta, 5.0);
}

float F_Disney_Diffuse(float cosTheta, float F_D90) {
  return 1.0 + (F_D90 - 1.0) * pow((1.0 - cosTheta), 5.0);
}

float D_GGX(float NoH, float roughness) {
  float alpha = roughness * roughness;
  float alpha_2 = alpha * alpha;
  float NoH_2 = NoH * NoH;
  float denom = (NoH_2 * (alpha_2 - 1.0) + 1.0);
  return alpha_2 / (PI * denom * denom);
}

float G1_Schlick_GGX(float NoV, float roughness) {
  // Disney remapping for analytical lights
  float r = 0.5 + 0.5 * roughness;

  float k = r * r / 2.0;
  return NoV / (NoV * (1.0 - k) + k);
}

float G_Smith(float NoV, float NoL, float roughness) {
  return G1_Schlick_GGX(NoV, roughness) * G1_Schlick_GGX(NoL, roughness);
}

vec3 brdf_CookTorrance(vec3 l, vec3 v, vec3 n, vec3 diffuse, float roughness,
                       float metallic) {
  vec3 h = normalize(l + v);

  float NoL = clamp(dot(n, l), 0.0, 1.0);
  float NoV = clamp(dot(n, v), 0.0, 1.0);
  float NoH = clamp(dot(n, h), 0.0, 1.0);
  float VoH = clamp(dot(v, h), 0.0, 1.0);


  /* Specular */
  vec3 F0_mixed = mix(F0_dielectric_base, diffuse, metallic);
  vec3 F = F_Schlick(VoH, F0_mixed);
  float D = D_GGX(NoH, roughness);
  float G = G_Smith(NoV, NoL, roughness);

  vec3 f_specular = F * D * G / (4.0 * NoL * NoV + 0.001);

  /**
   * Diffuse, from Disney "principled" BRDF v3
   *
   * NOTE: 0.2 chosen for the lowest F_D90 value:
   * Gives more softer edges than 0.5 in the paper.
   */
  float F_D90 = 0.2 + 2.0 * roughness * VoH * VoH;
  float kD = F_Disney_Diffuse(NoV, F_D90) * F_Disney_Diffuse(NoL, F_D90);

  vec3 f_diffuse = diffuse * INV_PI * kD;

  return (1.0 - metallic) * f_diffuse + f_specular;
}

vec3 bsdf(vec3 l, vec3 v, vec3 n, vec3 diffuse, float roughness,
          float metallic) {
  return brdf_CookTorrance(l, v, n, diffuse, roughness, metallic);
}

void main() {
  prepareLights();

  vec3 L_o = vec3(0);

  vec3 v = normalize(-fs_in.mvPosition.xyz);

  vec3 diffuse = getDiffuse();
  vec3 normal = getNormal();
  vec3 arm = getARM();
  vec3 emission = getEmission();
  float ao = arm.r;
  float roughness = arm.g;
  float metallic = arm.b;

  L_o += diffuse * ao * AMBIENT;
  L_o += emission;

  for (int i = 0; i < N_LIGHT; ++i) {
    DirectionalLight light = lights[i];

    vec3 L_i = vec3(1) * light.intensity;
    vec3 l = -light.dir;
    float NoL = dot(normal, l);

    if (NoL < 0.0) continue;

    vec3 f = bsdf(l, v, normal, diffuse, roughness, metallic);

    L_o += f * NoL * L_i;
  }

  fragColor = vec4(L_o, 1.0);
}

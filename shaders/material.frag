layout (location = 0) out vec4 fragColor;

uniform mat4 view; // For viewspace light

in VS_OUT {
  vec2 uv;
  vec3 vTangent;
  vec3 vNormal;
  vec4 mvPosition;
} fs_in;


/* Globals */

vec3 lightPosition = vec3(1.0, -2.0, 1.5);
float lightIntensity = 1.0f;

vec3 AMBIENT = vec3(0.04);
vec3 BASE_COLOR = vec3(0.75, 0.35, 0.75);

float specular = 0.8f;
float specular_exp = 400.f;
vec3 ambient = vec3(0.03);

void main() {
  lightPosition = (view * vec4(lightPosition, 1.0)).xyz;

  vec3 color;
  vec3 diffuse = BASE_COLOR;
  vec3 normal = fs_in.vNormal;

  vec3 l = normalize(lightPosition - fs_in.mvPosition.xyz);
  vec3 v = normalize(-fs_in.mvPosition.xyz);
  vec3 r = reflect(-l, normal);
  float NoL = max(dot(normal, l), 0.0f);

  vec3 k_d = diffuse;                                                
  vec3 f_s = specular * pow(max(dot(v, r), 0.0f), specular_exp) * vec3(1);
  vec3 k_a = ambient * diffuse;

  color = (k_d + f_s) * NoL * lightIntensity + k_a;

  fragColor = vec4(color, 1.0);
}

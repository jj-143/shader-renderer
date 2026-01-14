layout (location = 0) in vec3 aPosition;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec3 aTangent;
layout (location = 3) in vec2 aUV;

uniform mat4 viewModel;
uniform mat3 viewNormal;
uniform mat4 projection;

out VS_OUT {
   vec2 uv;
   vec3 vTangent;
   vec3 vNormal;
   vec4 mvPosition;
} vs_out;

void main() {
   vs_out.mvPosition = (viewModel * vec4(aPosition, 1.0f));
   vs_out.vTangent = normalize(viewNormal * aTangent);
   vs_out.vNormal = normalize(viewNormal * aNormal);
   vs_out.uv = aUV;

   gl_Position = vec4(projection * vs_out.mvPosition);
}

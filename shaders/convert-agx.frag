/**
 * AgX tonemapping implementation based on Filament, which in turn is based on
 * Blender's implementation.
 *
 * Input/Output: Linear Rec. 709 (Linear sRGB)
 * Tonemapped in Rec. 2020
 * 
 * Code from and "Minimal AgX implementation" from iolite-engine
 * https://iolite-engine.com/blog_posts/minimal_agx_implementation,
 * and Three.js.
 * Omitted 'AgX Look'.
 */

in vec2 uv;

layout (location = 0) out vec4 fragColor;

uniform sampler2D tDiffuse;
uniform float exposure;

// https://www.itu.int/pub/R-REP-BT.2407-2017
const mat3 LINEAR_REC2020_TO_LINEAR_SRGB = mat3(
	vec3( 1.6605, - 0.1246, - 0.0182 ),
	vec3( - 0.5876, 1.1329, - 0.1006 ),
	vec3( - 0.0728, - 0.0083, 1.1187 )
);

const mat3 LINEAR_SRGB_TO_LINEAR_REC2020 = mat3(
	vec3( 0.6274, 0.0691, 0.0164 ),
	vec3( 0.3293, 0.9195, 0.0880 ),
	vec3( 0.0433, 0.0113, 0.8956 )
);

// https://iolite-engine.com/blog_posts/minimal_agx_implementation
// Mean error^2: 3.6705141e-06
vec3 agxDefaultContrastApprox(vec3 x) {
  vec3 x2 = x * x;
  vec3 x4 = x2 * x2;
  
  return + 15.5     * x4 * x2
         - 40.14    * x4 * x
         + 31.96    * x4
         - 6.868    * x2 * x
         + 0.4298   * x2
         + 0.1191   * x
         - 0.00232;
}

const mat3 agx_mat = mat3(
  vec3( 0.856627153315983, 0.137318972929847, 0.11189821299995 ),
  vec3( 0.0951212405381588, 0.761241990602591, 0.0767994186031903 ),
  vec3( 0.0482516061458583, 0.101439036467562, 0.811302368396859 )
);

// explicit AgXOutsetMatrix generated from Filaments AgXOutsetMatrixInv
const mat3 agx_mat_inv = mat3(
  vec3( 1.1271005818144368, - 0.1413297634984383, - 0.14132976349843826 ),
  vec3( - 0.11060664309660323, 1.157823702216272, - 0.11060664309660294 ),
  vec3( - 0.016493938717834573, - 0.016493938717834257, 1.2519364065950405 )
);
  

vec3 agx(vec3 val) {
	// LOG2_MIN      = -10.0
	// LOG2_MAX      =  +6.5
	// MIDDLE_GRAY   =  0.18
  const float min_ev = -12.47393f; // log2( pow( 2, LOG2_MIN ) * MIDDLE_GRAY )
  const float max_ev = 4.026069f;  // log2( pow( 2, LOG2_MAX ) * MIDDLE_GRAY )

  // Input transform
  val = agx_mat * val;
  
  // Log2 space encoding
  val = clamp(log2(val), min_ev, max_ev);
  val = (val - min_ev) / (max_ev - min_ev);
  
  // Apply sigmoid function approximation
  val = agxDefaultContrastApprox(val);

  return val;
}

vec3 agxEotf(vec3 val) {
  // Undo input transform
  val = agx_mat_inv * val;
  
  // sRGB IEC 61966-2-1 2.2 Exponent Reference EOTF Display
  val = pow(val, vec3(2.2));

  return val;
}

void main() {
  vec3 color = texture(tDiffuse, uv).rgb;

  color *= exposure;

  color = LINEAR_SRGB_TO_LINEAR_REC2020 * color;

  color = agx(color);
  color = agxEotf(color);

  color = LINEAR_REC2020_TO_LINEAR_SRGB * color;

  fragColor = vec4(color, 1.0);
}

in vec2 uv;

layout (location = 0) out vec4 fragColor;

uniform sampler2D tDiffuse;

// IEC 61966-2-1 OETF
vec3 linearToSRGB(vec3 color) {
    return mix(
        1.055 * pow(color, vec3(1.0/2.4)) - 0.055,
        12.92 * color,
        lessThanEqual(color, vec3(0.0031308)));
}

void main() {
   fragColor = texture(tDiffuse, uv);
   fragColor.rgb = linearToSRGB(fragColor.rgb);
}

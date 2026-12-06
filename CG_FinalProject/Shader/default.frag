#version 330 core
in vec3 VertColor;
in vec2 TexCoord;
out vec4 FragColor;

uniform vec3 color = vec3(1.0, 1.0, 1.0);
uniform float transparency = 1.0;
uniform bool useTexture = false;
uniform sampler2D adTexture;

in vec3 worldPos;
uniform bool nightField;
uniform vec3 lamps[4];
uniform vec3 aims[4];

void main()
{
    vec4 surfaceColor = vec4(VertColor * color, transparency);
    if (useTexture)
        surfaceColor *= texture(adTexture, TexCoord);
    if (nightField) {
        float light = 0.0;
        for (int i = 0; i < 4; ++i) {
            vec3 ray = worldPos - lamps[i];
            float cone = dot(normalize(ray), normalize(aims[i] - lamps[i]));
            light += smoothstep(0.87, 0.99, cone) * 0.65;
        }
        surfaceColor.rgb *= vec3(0.26, 0.32, 0.47) + min(light, 0.72) * vec3(0.94, 0.98, 1.0);
    }
    FragColor = surfaceColor;
}

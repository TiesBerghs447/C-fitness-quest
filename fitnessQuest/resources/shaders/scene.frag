#version 330 core
// Achtergrond: verloop van onder naar boven met een zachte lichtvlek achter het lichaam.
// Schaduw: zwart dat naar de rand toe doorzichtig wordt, zodat het lichaam op de grond staat.
in vec2 vUv;

uniform int uMode;
uniform vec3 uTop;
uniform vec3 uBottom;
uniform vec3 uGlow;

out vec4 fragColor;

void main()
{
    if (uMode == 0)
    {
        vec3 color = mix(uBottom, uTop, vUv.y * 0.5 + 0.5);
        float spot = max(0.0, 1.0 - length(vec2(vUv.x * 0.9, vUv.y - 0.15)));
        color += uGlow * spot * spot;
        fragColor = vec4(color, 1.0);
    }
    else
    {
        float r = length(vUv);
        float alpha = pow(max(0.0, 1.0 - r * r), 2.0) * 0.55;
        fragColor = vec4(0.0, 0.0, 0.0, alpha);
    }
}

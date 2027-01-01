#version 330 core
// Fragment shader: de kleur van elke pixel. Blinn-Phong-belichting (basislicht + diffuus +
// glans) met een hoofdlicht en een zwakker tegenlicht, plus een randlicht langs de omtrek.
// uAlpha < 1 maakt een deel doorzichtig met een rasterpatroon (screen-door transparency: een deel
// van de pixels wordt weggelaten, zonder blending), uGlow laat de gekozen spier zacht oplichten.
in vec3 vPosition;
in vec3 vNormal;

uniform vec3 uColor;
uniform bool uPicking;
uniform float uAlpha;
uniform float uGlow;

out vec4 fragColor;

vec3 blinnPhong(vec3 normal, vec3 toLight, vec3 toEye, float strength)
{
    float diffuse = max(dot(normal, toLight), 0.0);
    vec3 halfway = normalize(toLight + toEye);
    float specular = pow(max(dot(normal, halfway), 0.0), 32.0) * 0.25;
    return strength * (diffuse * uColor + specular * vec3(1.0));
}

void main()
{
    if (uPicking)
    {
        fragColor = vec4(uColor, 1.0);   // vlakke kleur = nummer van het deel
        return;
    }

    if (uAlpha < 1.0)
    {
        // 4x4 Bayer-patroon: bij uAlpha 0.25 blijft ongeveer een kwart van de pixels staan
        const float bayer[16] = float[16](0.0, 8.0, 2.0, 10.0, 12.0, 4.0, 14.0, 6.0,
                                          3.0, 11.0, 1.0, 9.0, 15.0, 7.0, 13.0, 5.0);
        ivec2 cell = ivec2(gl_FragCoord.xy) % 4;
        if ((bayer[cell.y * 4 + cell.x] + 0.5) / 16.0 > uAlpha)
        {
            discard;
        }
    }

    vec3 toEye = normalize(-vPosition);
    // Een driehoek zonder oppervlak (na het vereenvoudigen) heeft normaal 0: normalize geeft dan NaN
    vec3 normal = length(vNormal) > 1e-4 ? normalize(vNormal) : toEye;
    if (dot(normal, toEye) < 0.0)
    {
        normal = -normal;   // binnenkant van een open model toch goed belichten
    }

    vec3 color = 0.18 * uColor;                                                   // basislicht
    color += blinnPhong(normal, normalize(vec3(0.5, 0.8, 0.9)), toEye, 0.85);    // hoofdlicht
    color += blinnPhong(normal, normalize(vec3(-0.6, 0.2, -0.7)), toEye, 0.30);  // tegenlicht
    float rim = pow(1.0 - max(dot(normal, toEye), 0.0), 3.0);
    color += rim * vec3(0.35, 0.45, 0.60);                                        // randlicht
    color += uGlow * (0.35 * uColor + rim * vec3(1.0, 0.85, 0.55));               // gloed

    if (any(isnan(color)) || any(isinf(color)))
    {
        color = uColor * 0.6;   // reken-uitschieter (bv. twee tegengestelde richtingen): geen gekleurde vlekjes
    }
    fragColor = vec4(pow(clamp(color, 0.0, 1.0), vec3(1.0 / 1.2)), 1.0);   // iets lichter, minder hard contrast
}

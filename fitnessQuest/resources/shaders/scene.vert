#version 330 core
// Vertex shader voor de omgeving van het lichaam, zonder eigen hoekpunten: de vier hoeken van een
// vierkant komen uit gl_VertexID (0 tot 3, getekend als GL_TRIANGLE_STRIP).
// uMode 0 = achtergrond over het hele scherm, uMode 1 = schaduw als plat vlak onder de voeten.
uniform int uMode;
uniform mat4 uMvp;

out vec2 vUv;   // -1 tot 1 over het vierkant

void main()
{
    vec2 corner = vec2((gl_VertexID & 1) == 0 ? -1.0 : 1.0, (gl_VertexID & 2) == 0 ? -1.0 : 1.0);
    vUv = corner;
    if (uMode == 0)
    {
        gl_Position = vec4(corner, 0.0, 1.0);
    }
    else
    {
        // De voeten staan op y = -1 (het model is 2 hoog en staat in het midden)
        gl_Position = uMvp * vec4(corner.x * 0.45, -1.002, corner.y * 0.28, 1.0);
    }
}

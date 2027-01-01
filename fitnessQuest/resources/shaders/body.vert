#version 330 core
// Vertex shader: rekent voor elk hoekpunt uit waar het op het scherm komt, en geeft de
// positie en normaal (in camera-ruimte) door aan de fragment shader voor de belichting.
in vec3 aPosition;
in vec3 aNormal;

uniform mat4 uMvp;
uniform mat4 uModelView;
uniform mat3 uNormalMatrix;

out vec3 vPosition;
out vec3 vNormal;

void main()
{
    vPosition = vec3(uModelView * vec4(aPosition, 1.0));
    vNormal = uNormalMatrix * aNormal;   // niet normaliseren: een normaal van 0 zou NaN geven (de fragment shader vangt dat op)
    gl_Position = uMvp * vec4(aPosition, 1.0);
}

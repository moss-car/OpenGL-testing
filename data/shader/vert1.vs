#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 vecColor;

uniform float ofs;
uniform mat4 trans;

out vec3 color;

void main() {
    vec3 npos = vec3(aPos.x + ofs, aPos.y, aPos.z);
    color = vecColor;
    gl_Position = trans * vec4(npos, 1.0f);
}
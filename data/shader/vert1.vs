#version 330 core

layout (location = 0) in vec3 aPos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 proj;

out vec3 color;

void main() {
    vec4 pos = vec4(aPos, 1.0f);
    gl_Position =  proj * view * model * pos;
}
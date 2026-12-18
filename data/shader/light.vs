#version 330 core

layout (location = 0) in vec3 aPos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 proj;
uniform vec3 color;
out vec3 ncolor;

void main() {
    ncolor = color;
    gl_Position =  proj * view * model * vec4(aPos, 1.0);
}
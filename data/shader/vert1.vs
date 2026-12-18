#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNorm;

uniform mat4 model;
uniform mat4 view;
uniform mat4 proj;
out vec3 norm;
out vec3 frag_pos;

void main() {
    norm = mat3(transpose(inverse(view * model))) * aNorm;
    frag_pos = vec3(view * model * vec4(aPos, 1.0));
    gl_Position =  proj * view * model * vec4(aPos, 1.0);
}
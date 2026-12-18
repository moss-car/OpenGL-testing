#version 330 core

in vec3 ncolor;
out vec4 frag_color;

void main() {
    frag_color = vec4(ncolor, 1.0);
}
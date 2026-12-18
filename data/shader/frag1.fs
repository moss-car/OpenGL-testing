#version 330 core

uniform mat4 view;
uniform vec3 base_color;
uniform vec3 light_color;
uniform vec3 light_source;
uniform vec3 camera_position;

in vec3 frag_pos;
in vec3 norm;
out vec4 frag_color;

void main() {
    float ambient = 0.1;
    vec3 light = (view * vec4(light_source, 1.0)).xyz;
    vec3 light_d = normalize(light - frag_pos);
    float diffuse = max(dot(norm, light_d), 0.0);
    vec3 view_d = normalize(frag_pos);
    vec3 reflect_d = reflect(light_d, norm);
    float specular = 0.5 * pow(max(dot(view_d, reflect_d), 0.0), 36);
    vec3 result = (ambient + (specular + diffuse) * light_color) * base_color;
    frag_color = vec4(result, 1.0);
}
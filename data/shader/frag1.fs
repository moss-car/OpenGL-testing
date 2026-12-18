#version 330 core

uniform mat4 view;
uniform vec3 base;
uniform vec3 lc_0, lc_1, ls_0, ls_1;

in vec3 frag_pos;
in vec3 norm;
out vec4 frag_color;

float diffuse_light(vec3 light, vec3 pos, vec3 norm, mat4 view) {
    vec3 n_light = (view * vec4(light, 1.0)).xyz;
    vec3 dir_light = normalize(n_light - pos);
    float diffuse = max(dot(dir_light, normalize(norm)), 0.0);
    return diffuse;
}

float specular_light(vec3 light, vec3 pos, vec3 norm, mat4 view) {
    vec3 n_light = (view * vec4(light, 1.0)).xyz;
    vec3 dir_light = normalize(pos - n_light);
    vec3 dir_view = normalize(-pos);
    vec3 dir_reflect = reflect(dir_light, normalize(norm));

    float specular = pow(max(dot(dir_view, dir_reflect), 0.0), 64);
    return 0.5 * specular;
}

void main() {
    float ambient = 0.1;
    float d0 = diffuse_light(ls_0, frag_pos, norm, view);
    float d1 = diffuse_light(ls_1, frag_pos, norm, view);
    float s0 = specular_light(ls_0, frag_pos, norm, view);
    float s1 = specular_light(ls_1, frag_pos, norm, view);
    vec3 one = 0.5 * lc_0 * (d0 + s0);
    vec3 two = 0.5 * lc_1 * (d1 + s1);
    vec3 result = (ambient + one + two) * base;
    frag_color = vec4(result, 1.0);
}
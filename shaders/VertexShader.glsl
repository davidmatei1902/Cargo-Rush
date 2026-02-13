#version 330

layout(location = 0) in vec3 v_position;
layout(location = 3) in vec3 v_color;

// Numele trebuie sa fie identice cu cele din C++ (loc_view_matrix etc.)
uniform mat4 Model;
uniform mat4 View;
uniform mat4 Projection;

out vec3 frag_color;

void main() {
    frag_color = v_color;
    gl_Position = Projection * View * Model * vec4(v_position, 1.0);
}
#version 330

in vec3 frag_color;

uniform float u_time_factor;      
uniform int u_is_central_station; 

layout(location = 0) out vec4 out_color;

void main() {
    vec3 final_color = frag_color;

    if (u_is_central_station == 1) {
        vec3 target_red = vec3(1.0, 0.0, 0.0);
        final_color = mix(frag_color, target_red, u_time_factor);
    }

    out_color = vec4(final_color, 1.0);
}
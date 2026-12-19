#version 330 core

in vec3 a_color;

layout (location = 0) out vec4 FragColor;

void main() {

    FragColor = vec4(a_color, 1.0);

}

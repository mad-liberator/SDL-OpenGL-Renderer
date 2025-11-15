#version 330 core

out vec4 FragColor;
in vec3 changing_colors;

void main(){
    FragColor = vec4(changing_colors, 1.0);
}

#version 330 core
layout (location = 0) in vec3 inPos;

uniform mat4 uModel, uView, uProj;

void main() {
    gl_Position = uProj * uView * uModel * vec4(inPos, 1.0);
    gl_PointSize = 2.5; // размер вершин-точек
}

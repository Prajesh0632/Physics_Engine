#pragma once



#include<string>

const std::string vertexShaderSource_floor = R"(

#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec4 color;


out vec4 vertexColor;


uniform mat4 projection;
uniform mat4 camera;


void main() {
   
gl_Position = projection * camera * vec4(aPos, 1.0);
vertexColor = color;

}

)";

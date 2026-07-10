#pragma once

#include<string>

const std::string fragmentShaderSource_floor = R"(

#version 330 core

in vec4 vertexColor;
out vec4 FragColor;


void main() {
 
FragColor = vertexColor;


}

)";
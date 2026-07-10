#pragma once

#include<string>

const std::string fragmentShaderSource_text = R"(

#version 330 core

out vec4 FragColor;
in vec2 TexCoord;

uniform sampler2D textAtlas;
uniform vec4 textColor;

void main() {
    float alpha = texture(textAtlas, TexCoord).r;
    FragColor = vec4(textColor.rgb, textColor.a * alpha);
    if (FragColor.a <= 0.0) discard;

}

)";

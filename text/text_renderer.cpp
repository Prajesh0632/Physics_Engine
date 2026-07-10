#include <iostream>


#include "text_renderer.hpp"

#include "../shaders/lists/text_vertex.hpp"
#include "../shaders/lists/text_fragment.hpp"




TextRenderer :: TextRenderer(std::string fnt, int fntSize, int window_width, int window_height) {
 
    font = fnt;
    fontSize = fntSize;
    window_W = window_width;
    window_H = window_height;


}


void TextRenderer :: init_freetype()
{
   
    if (FT_Init_FreeType(&ft))
    {
        std::cout << "ERROR::FREETYPE: Could not init FreeType Library" << std::endl;
        return;
        
    }

    if (FT_New_Face(ft, font.c_str(), 0, &face))
    {
        std::string fallback_path = font;
        if (font.find('/') == std::string::npos && font.find('\\') == std::string::npos)
        {
            fallback_path = "text/" + font;
        }

        if (FT_New_Face(ft, fallback_path.c_str(), 0, &face))
        {
            std::cout << "ERROR::FREETYPE: Failed to load font: " << font
                      << " (also tried " << fallback_path << ")" << std::endl;
            return;
        }
        
    }

    textAtlas = std::make_unique<Atlas>(ft,face,fontSize, window_W, window_H);




    

    

    


    





    
}

void TextRenderer::init_buffer() {

    vertexShader_source =  vertexShaderSource_text;
    fragmentShader_source = fragmentShaderSource_text;
    System::init_buffer();

    glUseProgram(shaderProgram);
    textAtlas->uniform_tex = glGetUniformLocation(shaderProgram, "textAtlas");
    textAtlas->uniform_color = glGetUniformLocation(shaderProgram, "textColor");
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textAtlas->tex);
    glUniform1i(textAtlas->uniform_tex, 0);
    glUniform4f(textAtlas->uniform_color, 1.0f, 1.0f, 1.0f, 1.0f);

}


void TextRenderer::update_buffer() {


    System::update_buffer();

}

void TextRenderer::writeText(std::string text, float x, float y) {
   
    texts.push_back({text,x,y});
    textAtlas->render_text(text,vertices,x,y);





   if(texts.size() == 1) {

     init_buffer();

   } 

   else {
    update_buffer();
   }

}


void TextRenderer::writeDynamicText(std::string text, float x, float y) {

    
    if(texts.size() > 0) texts.pop_back();
    texts.push_back({text,x,y});
    vertices.erase(vertices.begin(), vertices.end());
    textAtlas->render_text(text,vertices, x, y);
    init_buffer();
}


void TextRenderer::draw() {
    glUseProgram(shaderProgram);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textAtlas->tex);
    glUniform1i(textAtlas->uniform_tex, 0);
    glUniform4f(textAtlas->uniform_color, 1.0f, 1.0f, 1.0f, 1.0f);
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, vertices.size());
}

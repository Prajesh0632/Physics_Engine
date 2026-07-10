#pragma once
#include <memory>
#include <ft2build.h>
#include FT_FREETYPE_H  

#include <string>

#include "../resources/main_system.hpp"
#include "text_atlas.hpp"



class TextRenderer: System {

     public:
     FT_Library ft;
     FT_Face face;
     std::string font;
     std::unique_ptr<Atlas> textAtlas;
     
     int fontSize;
     int window_W, window_H;

     struct TextData
     {
          std::string text;
          float x, y;
     };

     std::vector<TextData>texts;
     
     
     TextRenderer(std::string, int, int, int);

     void init_freetype();

     void init_buffer();

     void update_buffer();


     void writeText(std::string, float, float);

     void writeDynamicText(std::string, float, float);

     void draw();




};
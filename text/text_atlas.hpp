#pragma once

#include <glad/gl.h>
#include <ft2build.h>
#include FT_FREETYPE_H  
#include <string>
#include <vector>


#include "../utils/vertex_struct.hpp"

class Atlas {
  
    public:
    GLuint tex;
    GLint uniform_tex;
    GLint uniform_color;


    float scale_x, scale_y;
    int tex_w, tex_h;


    struct CharacterBmp{

        float ax, ay; // advance x, y

        float bw, bh; // bitmap width, height

        float bl, bt; // bitmap left, bitmap top 

        float tx, ty; // x, y offset of gylph in texture coordinate


    }character[128];

    Atlas(FT_Library&, FT_Face&, int, int, int);
    

    void render_text(std::string, std::vector<Vertex>&, float, float);

};

#include <string>
#include <vector>
#include <iostream>
#include "text_atlas.hpp"
#define MAXWIDTH 512

int max(int a, int b)
{

    return ((a > b) ? a : b);
}







Atlas::Atlas(FT_Library &ft, FT_Face &face, int height, int window_w, int window_h)

{    
    scale_x = 2.0f / window_w;
    scale_y = 2.0f / window_h;

    FT_Set_Pixel_Sizes(face, 0, height);

    unsigned int roww = 0, rowh = 0;
    int w = 0, h = 0;

    for (int i = 32; i < 128; i++)
    {

        if (FT_Load_Char(face, i, FT_LOAD_RENDER))
        {
            fprintf(stderr, "Loading character %c failed!\n", i);
            continue;
        }

        if (roww + face->glyph->bitmap.width + 1 >= MAXWIDTH)
        {

            w = max(w, roww);
            h += rowh;
            roww = 0;
            rowh = 0;
        }

        roww += face->glyph->bitmap.width + 1;
        rowh = max(rowh, face->glyph->bitmap.rows);
    }

      w = max(w, roww);
      h += rowh;
      tex_w = w;
      tex_h = h;

        //create and bind texture (all characters into one)
        glActiveTexture(GL_TEXTURE0);
		glGenTextures(1, &tex);
		glBindTexture(GL_TEXTURE_2D, tex);

        //empty texture filled later
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, w, h, 0, GL_RED, GL_UNSIGNED_BYTE, 0);



        //We require 1 byte alignment when uploading texture data
		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

		// Clamping to edges is important to prevent artifacts when scaling 
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

		// Linear filtering usually looks best for text 
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        


        int offset_x = 0, offset_y = 0;

        for(int i = 32; i < 128; i++) {
              
            if (FT_Load_Char(face, i, FT_LOAD_RENDER))
        {
            fprintf(stderr, "Loading character %c failed!\n", i);
            continue;
        }

        if(offset_x + face->glyph->bitmap.width + 1 >= MAXWIDTH) {

            offset_y += rowh;
            rowh = 0;
            offset_x = 0;

        }

        glTexSubImage2D(GL_TEXTURE_2D, 0, offset_x, offset_y, face->glyph->bitmap.width, face->glyph->bitmap.rows, GL_RED, GL_UNSIGNED_BYTE, face->glyph->bitmap.buffer);
        character[i].ax = face->glyph->advance.x >> 6;
		character[i].ay = face->glyph->advance.y >> 6;

			character[i].bw = face->glyph->bitmap.width;
			character[i].bh = face->glyph->bitmap.rows;

			character[i].bl = face->glyph->bitmap_left;
			character[i].bt = face->glyph->bitmap_top;

			character[i].tx = offset_x / (float)w;
			character[i].ty = offset_y / (float)h;

			rowh = max(rowh, face->glyph->bitmap.rows);
			offset_x += face->glyph->bitmap.width + 1;





         

        }

    


        





}



void Atlas::render_text(std::string text, std::vector<Vertex> &vertices, float x, float y)
{
    for (unsigned char c : text)
    {
        if (c < 32 || c >= 128)
        {
            continue;
        }

        const float x2 = x + character[c].bl * scale_x;
        const float y2 = -y - character[c].bt * scale_y;
        const float w = character[c].bw * scale_x;
        const float h = character[c].bh * scale_y;

        x += character[c].ax * scale_x;
        y += character[c].ay * scale_y;

        if (!w || !h)
        {
            continue;
        }

        const float u1 = character[c].tx;
        const float v1 = character[c].ty;
        const float u2 = u1 + (character[c].bw / (float)tex_w);
        const float v2 = v1 + (character[c].bh / (float)tex_h);

        // r,g channels are repurposed as UV data for text rendering.
        const Vertex p1 = {x2, -y2, 0.0f, u1, v1, 0.0f, 1.0f};
        const Vertex p2 = {x2 + w, -y2, 0.0f, u2, v1, 0.0f, 1.0f};
        const Vertex p3 = {x2, -y2 - h, 0.0f, u1, v2, 0.0f, 1.0f};
        const Vertex p4 = {x2 + w, -y2, 0.0f, u2, v1, 0.0f, 1.0f};
        const Vertex p5 = {x2, -y2 - h, 0.0f, u1, v2, 0.0f, 1.0f};
        const Vertex p6 = {x2 + w, -y2 - h, 0.0f, u2, v2, 0.0f, 1.0f};

        vertices.insert(vertices.end(), {p1,p2,p3,p4,p5,p6});
    }
}


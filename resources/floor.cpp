#include <glad/gl.h>
#include "floor.hpp"

Floor::Floor(float _x, float _y, float _z, float l, float w, std::vector<Vertex>& vertices){

    x = _x;
    y = _y;
    z = _z;
    length = l;
    width  = w;

    cellSize_x = length / horizontal_blocks;
    cellSize_z = width / vertical_blocks;

    get_floor_vertex(vertices);



  }


  void Floor::get_floor_vertex(std::vector<Vertex>& vertices){
          
   float x1 = x, y1 = y, z1 = z, r, g, b;

   Vertex top_left, top_right, bottom_right, bottom_left;


   for(int i = 0; i < horizontal_blocks; i++) {
            
        z1 = z;
        for(int j = 0; j < vertical_blocks; j++) {
            
            float color =  ((i + j) % 2) * 1.0f;
            r = color;
            g = color;
            b = color;
          
           
            
            
            //calculating vertex for drawing traingles (2 triangles = rectangle)
            bottom_left  = {x1, y1, z1, r, g, b, 1.0f};
            bottom_right = {x1 + cellSize_x, y1, z1, r, g, b, 1.0f};
            top_left     = {x1, y1, z1 - cellSize_z, r, g, b, 1.0f};
            top_right    = {x1 + cellSize_x, y1, z1 - cellSize_z, r, g, b, 1.0f};


            vertices.push_back(bottom_left);
            vertices.push_back(bottom_right);
            vertices.push_back(top_left);

            vertices.push_back(top_left);
            vertices.push_back(top_right);
            vertices.push_back(bottom_right);


            z1 -= cellSize_z;


            

        }

        x1 += cellSize_x;



   }


  }


  void Floor::draw() {
    glDrawArrays(GL_TRIANGLES ,0, 6 * horizontal_blocks * vertical_blocks);
  }

#pragma once
#include <iostream>
#include<vector>

#include "../utils/vertex_struct.hpp"

const int horizontal_blocks = 80;
const int vertical_blocks   = 80;




class Floor{

public:
  float x, y, z, length, width, cellSize_x, cellSize_z;


  Floor(float, float, float, float, float, std::vector<Vertex>&);

  void get_floor_vertex(std::vector<Vertex>&);

  void draw();


};

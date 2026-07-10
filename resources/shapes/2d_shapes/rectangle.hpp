#pragma once 
#include <glm/glm.hpp>

#include "../../../utils/vertex_struct.hpp"


class Rectangle {

    public:

    glm::vec3 position;
    float w, h;

    Rectangle(glm::vec3, float, float);

    void get_rectangle_vertex(std::vector<Vertex>&);

      
      

};
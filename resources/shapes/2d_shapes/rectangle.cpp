 #include "rectangle.hpp"

 Rectangle::Rectangle(glm::vec3 pos, float width, float height) {
                
        position = pos;
        w = width;
        h = height;


    }

    void Rectangle::get_rectangle_vertex(std::vector<Vertex>& vertices) {
            
        Vertex v1, v2, v3, v4;
        float r, g, b, a;
        r = g = b = 0.1f, a = 0.2f;

        v1 = {position.x, position.y, position.z, r, g, b, a};
        v2 = {position.x, position.y - h, position.z, r, g, b, a};
        v3 = {position.x + w, position.y - h, position.z, r, g, b, a};
        v4 = {position.x + w, position.y, position.z, r, g, b, a};

        vertices.insert(vertices.end(),{v1,v2,v3});
        vertices.insert(vertices.end(), {v1,v4,v3});

    }


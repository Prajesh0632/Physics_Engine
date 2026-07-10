#pragma once 

#include<glm/gtc/type_ptr.hpp>
#include <vector>

#include "../world_system.hpp"
#include "../../resources/floor.hpp"
#include "../../shaders/lists/floor_vertex.hpp"
#include "../../shaders/lists/floor_fragment.hpp"


class FloorSystem : public WorldSystem {
       
    public:
    std::vector<Floor>floor_collections;


    void create(float, float, float, float, float);

    void init_buffer();

    void update_buffer();

    void draw(const glm::mat4&, const glm::mat4&);



   


};

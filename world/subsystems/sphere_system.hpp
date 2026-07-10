#pragma once 
#include <glm/gtc/type_ptr.hpp>
#include <vector>

#include "../world_system.hpp"
#include "../../resources/shapes/3d_shapes/sphere.hpp"


class SphereSystem : public WorldSystem {
       
    public:
    std::vector<Sphere>sphere_collections;


    void create(float, float, float, float, glm::vec3);

    void init_buffer();

    void update_buffer();

    void draw(const glm::mat4&, const glm::mat4&);
    
     void physics(float);

};

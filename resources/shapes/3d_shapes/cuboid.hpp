#pragma once
#include <glm/glm.hpp>
#include <vector>
#include <memory>
#include "../../../utils/vertex_struct.hpp"
#include "../../../Physics/physics.hpp"

class Cuboid
{

public:
    float l, w, h;

    int total_points = 36;
    
    const float rest_coeff  = 0.1;

    
    glm::vec3 center = glm::vec3(0.0f);

    glm::vec3 translate = glm::vec3(0.0f);

    glm::vec3 velocity;

    glm::mat4 modelMatrix = glm::mat4(1.0f);

    std::unique_ptr<Physics> physics_engine;


Cuboid(float, float, float, float, float, float, glm::vec3);

void init(std::vector<Vertex>&);

void applyPhysics(float dt);

void updatePos();
};
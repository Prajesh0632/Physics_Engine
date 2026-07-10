#pragma once
#include "shape_spawn.hpp"
#include <glm/glm.hpp>


struct RigidBody
{
    int bodyID;
    ShapeType rigidBodyType;

    glm::vec3 position;
    glm::vec3 velocity;

    float radius;
    float length, width, height;

    float mass;

    float isOnGround;


    
    
};
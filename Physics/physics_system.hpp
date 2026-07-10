#pragma once
#include <memory>
#include <glm/glm.hpp>
#include <vector>
#include "../utils/shape_spawn.hpp"
#include "../utils/rigidbody_struct.hpp"
#include "../utils/physics_constant.hpp"

class Physics;




class PhysicsSystem {

    public:

    PhysicsSystem();

    std::vector<RigidBody> rigidBody_collections;

    std::unique_ptr<Physics> physics_engine;

    
      
     
     void motion(float);
     void check_collision();
     
     
      


};
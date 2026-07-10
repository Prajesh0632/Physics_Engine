#pragma once 

#include "../utils/translation_struct.hpp"
#include "../utils/shape_spawn.hpp"
#include <glm/glm.hpp>

struct RigidBody;

class Physics {
  
    public:



      

        
        void move(RigidBody&, float);

        void gravity(RigidBody&, float);

        void friction(RigidBody&, float);

        void collision(RigidBody&, RigidBody&);

        

        private:
          void collision_sphereSphere(RigidBody&, RigidBody&);
          void collision_sphereFloor(RigidBody&, RigidBody&);
          void collision_sphereWall(RigidBody&, RigidBody&);
          void collision_sphereCuboid(RigidBody&, RigidBody&);
          void collision_cuboidCuboid(RigidBody&, RigidBody&);
          void collision_cuboidFloor(RigidBody&, RigidBody&);
         void collision_cuboidWall(RigidBody&, RigidBody&);


          void resolveCollision_sphereSphere(RigidBody&, RigidBody&);
          void resolveCollision_sphereFloor(RigidBody&, RigidBody&);
          void resolveCollision_cuboidFloor(RigidBody&, RigidBody&);
          void resolveCollision_cuboidCuboid(RigidBody&, RigidBody&, float, float, float);
          void resolveCollision_cuboidWall(RigidBody&, RigidBody&, float, float, float);













};



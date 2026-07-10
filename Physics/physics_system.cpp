#include "physics.hpp"
#include "physics_system.hpp"

PhysicsSystem::PhysicsSystem() {
    physics_engine = std::make_unique<Physics>();
}

void PhysicsSystem::motion(float dt) {
      
    for(auto& rigidBody : rigidBody_collections) {
          
        if(rigidBody.rigidBodyType == ShapeType::Sphere || rigidBody.rigidBodyType == ShapeType::Cuboid) {
           
            physics_engine->move(rigidBody, dt);
              
        }

    }

}



void PhysicsSystem::check_collision() {
     
    //Sphere first
    
    for(int i = 0; i < rigidBody_collections.size(); i++) {
        auto& body1 = rigidBody_collections[i];

        if(body1.rigidBodyType != ShapeType::Sphere) continue;

        for(int j = 0; j < rigidBody_collections.size(); j++) {

            if(i == j) continue;
            
            auto& body2 = rigidBody_collections[j];

            physics_engine->collision(body1, body2);


        }
    }




    //Cuboid next skipping sphere

    for(int i = 0; i < rigidBody_collections.size(); i++) {
        auto& body1 = rigidBody_collections[i];

        if(body1.rigidBodyType != ShapeType::Cuboid) continue;

        for(int j = 0; j < rigidBody_collections.size(); j++) {
            
            auto& body2 = rigidBody_collections[j];
            if(i == j || body2.rigidBodyType == ShapeType::Sphere) continue;


            physics_engine->collision(body1, body2);


        }
    }
    

}

#include "../world/subsystems/sphere_system.hpp"
#include "../world/subsystems/floor_system.hpp"
#include "../world/subsystems/cuboid_system.hpp"
#include "../Physics/physics_system.hpp"
#include "world_handler.hpp"




WorldHandle::WorldHandle() {
    sphere_sys = std::make_unique<SphereSystem>();
    floor_sys = std::make_unique<FloorSystem>();
    cuboid_sys = std::make_unique<CuboidSystem>();

    physics_sys = std::make_unique<PhysicsSystem>();


}

void WorldHandle::create_sphere(float x, float y, float z, float r, glm::vec3 vel)
    {

        sphere_sys->create(x, y, z, r, vel);

        int bodyId = sphere_sys->sphere_collections.size() - 1;

        float volume = 4 * glm::pi<float>() / 3 * r * r * r;
        float mass = volume * sphere_density;
        
        physics_sys->rigidBody_collections.push_back({bodyId, ShapeType::Sphere, glm::vec3(x, y, z), vel, r, 0.0f, 0.0f, 0.0f, mass, false});

    }

    void WorldHandle::create_cuboid(float x, float y, float z, float l, float w, float h, glm::vec3 vel) {

        cuboid_sys->create(x, y, z, l, w, h, vel);

        int bodyId = cuboid_sys->cuboid_collections.size() - 1;

        float volume = l * w * h;
        float mass = volume * cuboid_density;



        physics_sys->rigidBody_collections.push_back({bodyId, ShapeType::Cuboid, glm::vec3(x, y, z), vel, 0.0f, l, w, h, 1.0f, false});

    }


    void WorldHandle::create_wall(float x, float y, float z, float l, float w, float h, glm::vec3 vel) {

        cuboid_sys->create(x, y, z, l, w, h, vel);

        int bodyId = cuboid_sys->cuboid_collections.size() - 1;


        physics_sys->rigidBody_collections.push_back({bodyId, ShapeType::Wall, glm::vec3(x, y, z), vel, 0.0f, l, w, h, 1.0f, false});

    }


    

    void WorldHandle::create_floor(float x, float y, float z, float l, float w)
    {
         floor_sys->create(x,y,z,l,w);

         int bodyId = floor_sys->floor_collections.size() - 1;


         physics_sys->rigidBody_collections.push_back({bodyId, ShapeType::Floor, glm::vec3(x, y, z), glm::vec3(0.0f, 0.0f, 0.0f), 0.0f, l, w, 0.0f, 1.0f, false});

    }

    

    void WorldHandle::draw_sphere(const glm::mat4 &projection_matrix, const glm::mat4 &view_matrix)
    {

        sphere_sys->draw(projection_matrix, view_matrix);
    }


   

     void WorldHandle::draw_cuboid(const glm::mat4 &projection_matrix, const glm::mat4 &view_matrix)
    {

        cuboid_sys->draw(projection_matrix, view_matrix);
    }

    void WorldHandle::draw_floor(const glm::mat4 &projection, const glm::mat4 &viewMatrix)
    {
           floor_sys->draw(projection, viewMatrix);
       
    }



    void WorldHandle::physics(float dt) {

        physics_sys->motion(dt);
        physics_sys->check_collision();

    }




    //Update actual shape positions after physics
    void WorldHandle::update_shapes_position() {
           
        for(auto& body : physics_sys->rigidBody_collections) {
              
              if(body.rigidBodyType == ShapeType::Sphere) {

                auto& sphere = sphere_sys->sphere_collections[body.bodyID];
                sphere.translate = body.position - sphere.centre;
                sphere.updatePos();

              }

              if(body.rigidBodyType == ShapeType::Cuboid) {
                  
                auto& cuboid = cuboid_sys->cuboid_collections[body.bodyID];
                cuboid.translate = body.position - cuboid.center;
                cuboid.updatePos();

              }


              if(body.rigidBodyType == ShapeType::Wall) {
                auto& wall = cuboid_sys->cuboid_collections[body.bodyID];
                wall.translate = glm::vec3(0.0f, 0.0f, 0.0f);
                wall.updatePos();
              }





        }

    }


    WorldHandle::~WorldHandle() = default;
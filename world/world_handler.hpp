#pragma once
#include <vector>
#include <memory>
#include <glm/glm.hpp>


#include "../resources/manager.hpp"



class SphereSystem;
class FloorSystem;
class CuboidSystem;
class PhysicsSystem;

class WorldHandle : public Manage_Shapes
{

public:

   WorldHandle();

   std::unique_ptr<SphereSystem> sphere_sys;
   std::unique_ptr<FloorSystem> floor_sys;
   std::unique_ptr<CuboidSystem> cuboid_sys;

   std::unique_ptr<PhysicsSystem> physics_sys;
    
    
       
   


    void create_sphere(float, float, float, float, glm::vec3);

    void create_cuboid(float, float, float, float, float, float, glm::vec3);

    void create_wall(float, float, float, float, float, float, glm::vec3);

    void create_floor(float, float, float, float, float);

    
    


    void draw_sphere(const glm::mat4&, const glm::mat4&);

    void draw_cuboid(const glm::mat4&, const glm::mat4&);

    void draw_floor(const glm::mat4&, const glm::mat4&);


    

    void physics(float);

    void update_shapes_position();

    ~WorldHandle();
    
};
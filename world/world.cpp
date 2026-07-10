#include "world.hpp"


 // transformations
#include "../transformations/projections/perspective.hpp"



// inputs
#include "../camera/inputs/process.hpp"

// resources
#include "../resources/floor.hpp"
#include "../resources/shapes/3d_shapes/sphere.hpp"


#include "../utils/shape_spawn.hpp"

#include "../utils/coordinate.hpp"
 
  
   //initialize the world
    void World::init(float aspectRatio) {
     
    world_manager = std::make_unique<WorldHandle>();




     //Sphere creation
    world_manager->create_sphere(0.0f, 10.0f, -3.0f, 0.5f, glm::vec3(0.0f, 0.0f, 0.0f));
    world_manager->create_sphere(3.0f,100.0f,-3.0f, 0.7f,  glm::vec3(0.0f, 0.0f, 0.0f));

    


    
    // Floor creation
    world_manager->create_floor(-100.0f, -1.0f, 100.0f, 150.0f, 150.0f);

    world_manager->create_cuboid(2.0f, 3.0f, -8.0f, 0.5f, 0.5f, 0.5f,  glm::vec3(0.0f, 0.0f, 0.0f));
    

    //setting up camera and projection matrix
    cam = std::make_unique<Camera>(0.0f, 0.0f, 2.0f);
    get_projection(projection, aspectRatio);

   


   




    }


    //run the world
    Coordinate World::run(GLFWwindow* Window, SpawnShape shape, float dt) {

         if(shape.toSpawn) {

            if(shape.shape == ShapeType::Sphere) {
                   world_manager->create_sphere(shape.shape_vertex.x, shape.shape_vertex.y, shape.shape_vertex.z, shape.radius, shape.velocity);
            }

            if(shape.shape == ShapeType::Cuboid) {

               world_manager->create_cuboid(shape.shape_vertex.x, shape.shape_vertex.y, shape.shape_vertex.z, shape.length, shape.widht, shape.height, shape.velocity);
            }

            if(shape.shape == ShapeType::Wall) {
               world_manager->create_cuboid(shape.shape_vertex.x, shape.shape_vertex.y, shape.shape_vertex.z, shape.length, shape.widht, shape.height, shape.velocity);


            }
         }

         process_input(Window, *cam);
         cam->getView();


       world_manager->physics(dt);


        world_manager->update_shapes_position();

         //Floor Drawing
        world_manager->draw_floor(projection, cam->viewMatrix);

        world_manager->draw_sphere(projection, cam->viewMatrix);

        world_manager->draw_cuboid(projection, cam->viewMatrix);

        
        return Coordinate{cam->position.x, cam->position.y, cam->position.z};

       
        
        

    }

    World::~World() = default;
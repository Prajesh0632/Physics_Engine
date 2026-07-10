#include "../utils/rigidbody_struct.hpp"
#include "../utils/physics_constant.hpp"
#include "physics.hpp"
#include <iostream>

  
  void Physics::move(RigidBody& body, float dt) {

      gravity(body, dt);  
      friction(body, dt); 
      body.position += body.velocity * dt;

  }


  void  Physics::gravity(RigidBody& body, float dt) {

    body.velocity.y = body.velocity.y - g * dt;

    // body.isOnGround = body.velocity.y < 0.001;
    
           
  }
   
  

  void Physics::friction(RigidBody& body, float dt) {

    
    float vx = body.velocity.x;
    float vz = body.velocity.z;
    
    /* 
         
    F - Fr = ma 
    since F = 0 
    ma = -Fr 
    ma = - umg 
    a = -ug 
    a is in x-z plane 
    in component form 
    a = -ug.(v / |v|) ->direction in opposite to the velocity (v = (vx, vy)   ,|v| = sqrt(vx^2 + vz^2))
    ax = -ug. (vx / |v|)
    az = -ug. (vz / |v|)

    */

    float net_acceleration = -floor_friction_coefficient * g;
    float speed =  glm::sqrt(vx * vx + vz * vz);

     if (speed < 0.00001) {                                                                               
          body.velocity.x = 0.0f;                                                                                                         
          body.velocity.z = 0.0f;                                                                                                         
          return;                                                                                                                         
      }        

    float acceleration_x = net_acceleration * (vx / speed);
    float acceleration_z = net_acceleration * (vz / speed);

    body.velocity.x = body.velocity.x + acceleration_x * dt;
    body.velocity.z = body.velocity.z + acceleration_z * dt;

    
  }


  void Physics::collision(RigidBody& body1, RigidBody& body2) {
        
    //Sphere-Sphere collision check
    if(body1.rigidBodyType == ShapeType::Sphere && body2.rigidBodyType == ShapeType::Sphere) {

      collision_sphereSphere(body1, body2);

    }

    
    //Sphere-FLoor collision check
    if(body1.rigidBodyType == ShapeType::Sphere && body2.rigidBodyType == ShapeType::Floor) {

      collision_sphereFloor(body1, body2);

    }


    //Sphere-Wall collision check
    if(body1.rigidBodyType == ShapeType::Sphere && body2.rigidBodyType == ShapeType::Wall) {

    }


    //Sphere-Cuboid collision check
    if(body1.rigidBodyType == ShapeType::Sphere && body2.rigidBodyType == ShapeType::Cuboid) {

    }

    

    //Cuboid-FLoor collision check
    if(body1.rigidBodyType == ShapeType::Cuboid && body2.rigidBodyType == ShapeType::Floor) {

      collision_cuboidFloor(body1, body2);

    }

    //Sphere-Cuboid collision check
    if(body1.rigidBodyType == ShapeType::Cuboid && body2.rigidBodyType == ShapeType::Cuboid) {
          
      collision_cuboidCuboid(body1, body2);
    }



    //Cuboid-Wall collision check
    if(body1.rigidBodyType == ShapeType::Cuboid && body2.rigidBodyType == ShapeType::Wall) {

    }


  }



  void Physics::collision_sphereSphere(RigidBody& sphere1, RigidBody& sphere2) {

    float distance = glm::length(sphere1.position - sphere2.position);
    bool condition = distance < sphere1.radius + sphere2.radius;

    if(condition) {

      resolveCollision_sphereSphere(sphere1, sphere2);

    }
    
    

  }

  void Physics::collision_sphereFloor(RigidBody& sphere, RigidBody& floor) {

    float distance = sphere.position.y - sphere.radius;
    bool condition = distance < floor.position.y;

    if(condition) {
         
       resolveCollision_sphereFloor(sphere, floor);

    }
     
  }


  void Physics::collision_sphereWall(RigidBody& sphere, RigidBody& wall) {

  }




  void Physics::collision_sphereCuboid(RigidBody& sphere, RigidBody& cuboid) {

  }



  void Physics::collision_cuboidCuboid(RigidBody& cuboid1, RigidBody& cuboid2) {
    
     float cuboid1_xmin, cuboid1_xmax, cuboid1_ymin, cuboid1_ymax, cuboid1_zmin, cuboid1_zmax;
     float cuboid2_xmin, cuboid2_xmax, cuboid2_ymin, cuboid2_ymax, cuboid2_zmin, cuboid2_zmax;

    cuboid1_xmin = cuboid1.position.x - cuboid1.length / 2;
    cuboid1_xmax = cuboid1_xmin + cuboid1.length;
    cuboid1_ymin = cuboid1.position.y - cuboid1.height / 2;
    cuboid1_ymax = cuboid1_ymin + cuboid1.height;
    cuboid1_zmin = cuboid1.position.z - cuboid1.width / 2;
    cuboid1_zmax = cuboid1_zmin + cuboid1.width;

    cuboid2_xmin = cuboid2.position.x - cuboid2.length / 2;
    cuboid2_xmax = cuboid2_xmin + cuboid2.length;
    cuboid2_ymin = cuboid2.position.y - cuboid2.height / 2;
    cuboid2_ymax = cuboid2_ymin + cuboid2.height;
    cuboid2_zmin = cuboid2.position.z - cuboid2.width / 2;
    cuboid2_zmax = cuboid2_zmin + cuboid2.width;

    bool overlapX = (cuboid1_xmax > cuboid2_xmin && cuboid1_xmin < cuboid2_xmax);
    bool overlapY = (cuboid1_ymax > cuboid2_ymin && cuboid1_ymin < cuboid2_ymax);
    bool overlapZ = (cuboid1_zmax > cuboid2_zmin && cuboid1_zmin < cuboid2_zmax);
    
    
    if(overlapX && overlapY && overlapZ) {

      float overlap_dist_x = glm::min(cuboid1_xmax, cuboid2_xmax) - glm::max(cuboid1_xmin, cuboid2_xmin);
      float overlap_dist_y = glm::min(cuboid1_ymax, cuboid2_ymax) - glm::max(cuboid1_ymin, cuboid2_ymin);
      float overlap_dist_z = glm::min(cuboid1_zmax, cuboid2_zmax) - glm::max(cuboid1_zmin, cuboid2_zmin);


       
      resolveCollision_cuboidCuboid(cuboid1, cuboid2, overlap_dist_x, overlap_dist_y, overlap_dist_z);

    }

     

   
   

          

  }


  void Physics::collision_cuboidFloor(RigidBody& cuboid, RigidBody& floor) {

      float distance = cuboid.position.y - cuboid.height / 2;
      bool condition = distance < floor.position.y;

      if(condition) {
        
        resolveCollision_cuboidFloor(cuboid, floor);

      }

      

  }



   void Physics::collision_cuboidWall(RigidBody& cuboid1, RigidBody& Wall) {
    
     float cuboid1_xmin, cuboid1_xmax, cuboid1_ymin, cuboid1_ymax, cuboid1_zmin, cuboid1_zmax;
     float wall_xmin, wall_xmax, wall_ymin, wall_ymax, wall_zmin, wall_zmax;

    cuboid1_xmin = cuboid1.position.x - cuboid1.length / 2;
    cuboid1_xmax = cuboid1_xmin + cuboid1.length;
    cuboid1_ymin = cuboid1.position.y - cuboid1.height / 2;
    cuboid1_ymax = cuboid1_ymin + cuboid1.height;
    cuboid1_zmin = cuboid1.position.z - cuboid1.width / 2;
    cuboid1_zmax = cuboid1_zmin + cuboid1.width;

    wall_xmin = Wall.position.x - Wall.length / 2;
    wall_xmax = wall_xmin + Wall.length;
    wall_ymin = Wall.position.y - Wall.height / 2;
    wall_ymax = wall_ymin + Wall.height;
    wall_zmin = Wall.position.z - Wall.width / 2;
    wall_zmax = wall_zmin + Wall.width;

    bool overlapX = (cuboid1_xmax > wall_xmin && cuboid1_xmin < wall_xmax);
    bool overlapY = (cuboid1_ymax > wall_ymin && cuboid1_ymin < wall_ymax);
    bool overlapZ = (cuboid1_zmax > wall_zmin && cuboid1_zmin < wall_zmax);
    
    
    if(overlapX && overlapY && overlapZ) {

      float overlap_dist_x = glm::min(cuboid1_xmax, wall_xmax) - glm::max(cuboid1_xmin, wall_xmin);
      float overlap_dist_y = glm::min(cuboid1_ymax, wall_ymax) - glm::max(cuboid1_ymin, wall_ymin);
      float overlap_dist_z = glm::min(cuboid1_zmax, wall_zmax) - glm::max(cuboid1_zmin, wall_zmin);


       
      resolveCollision_cuboidWall(cuboid1, Wall, overlap_dist_x, overlap_dist_y, overlap_dist_z);

    }


  }

  


  void Physics::resolveCollision_sphereSphere(RigidBody& sphere1, RigidBody& sphere2) {
     

    float massSum = sphere1.mass + sphere2.mass;

    //for first sphere
    glm::vec3 normal = sphere2.position - sphere1.position;
    glm::vec3 rel_velocity = sphere2.velocity - sphere1.velocity;


    glm::vec3 numerator_1 = (2 * sphere2.mass) * glm::dot(-normal, -rel_velocity) * (-normal);
    glm::vec3 numerator_2 = (2 * sphere1.mass) * glm::dot(normal, rel_velocity) * (normal);
    float denominator = (massSum) * glm::length(normal) * glm::length(normal);
    
    float overlap = sphere1.radius + sphere2.radius - glm::length(normal);

    
    if(denominator < 0.00001) {
          
      return;

    }

    sphere1.position -= (normal /  glm::length(normal)) * 0.5f * overlap;
    sphere2.position += (normal/  glm::length(normal))  * 0.5f * overlap;


    sphere1.velocity = sphere1.velocity - (numerator_1 / denominator);
    sphere2.velocity = sphere2.velocity - (numerator_2 / denominator);






    

        
  }




  void Physics::resolveCollision_sphereFloor(RigidBody& sphere, RigidBody& floor) {

        sphere.position.y = floor.position.y + sphere.radius;
        sphere.velocity.y = -sphere.velocity.y * sphere_restitution;


     
  }


  void Physics::resolveCollision_cuboidFloor(RigidBody& cuboid, RigidBody& floor) {

            cuboid.position.y = floor.position.y + cuboid.height / 2;
            cuboid.velocity.y = -cuboid.velocity.y * cuboid_restitution;
  }


  void Physics::resolveCollision_cuboidCuboid(RigidBody& cuboid1, RigidBody& cuboid2, float dx, float dy, float dz) {


     
    int resolve_direction;

    
    if (dx <= dy && dx <= dz) resolve_direction = 0;

    else if (dy <= dx && dy <= dz) resolve_direction = 1;

    else resolve_direction = 2;


    glm::vec3 normal = cuboid2.position - cuboid1.position;
    float overlap;

    if(resolve_direction == 0) {
      normal = glm::vec3(normal.x >= 0 ? 1 : -1, 0, 0);
      overlap = dx;

    }

    if(resolve_direction == 1) {
      normal = glm::vec3(0, normal.y >= 0 ? 1 : -1, 0);
      overlap = dy;

    }

    if(resolve_direction == 2) {

      normal = glm::vec3(0, 0,  normal.z >= 0 ? 1 : -1);
      overlap = dz;

    }


    cuboid1.position -= normal * static_cast<float>(0.5f * overlap);
    cuboid2.position += normal * static_cast<float>(0.5f * overlap);

    //normal components
    float u1_n = glm::dot(cuboid1.velocity, normal);
    float u2_n = glm::dot(cuboid2.velocity, normal);

    float m1 = cuboid1.mass;
    float m2 = cuboid2.mass;

    float v1_n = (m1 * u1_n + m2 * u2_n - m2 *(u1_n - u2_n)) / (m1 + m2);
    float v2_n = (m1 * u1_n + m2 * u2_n + m1 *(u1_n - u2_n)) / (m1 + m2);    
    
    //tangential velocity 
    glm::vec3 u1_t = cuboid1.velocity - u1_n * normal;
    glm::vec3 u2_t = cuboid2.velocity - u2_n * normal;

    cuboid1.velocity = u1_t + v1_n * normal;
    cuboid2.velocity = u2_t + v2_n * normal;





    


      

           
  }



   void Physics::resolveCollision_cuboidWall(RigidBody& cuboid1, RigidBody& Wall, float dx, float dy, float dz) {

    
    float wallMass = 10e7;
     
    int resolve_direction;

    
    if (dx <= dy && dx <= dz) resolve_direction = 0;

    else if (dy <= dx && dy <= dz) resolve_direction = 1;

    else resolve_direction = 2;


    glm::vec3 normal = Wall.position - cuboid1.position;
    float overlap;

    if(resolve_direction == 0) {
      normal = glm::vec3(normal.x >= 0 ? 1 : -1, 0, 0);
      overlap = dx;

    }

    if(resolve_direction == 1) {
      normal = glm::vec3(0, normal.y >= 0 ? 1 : -1, 0);
      overlap = dy;

    }

    if(resolve_direction == 2) {

      normal = glm::vec3(0, 0,  normal.z >= 0 ? 1 : -1);
      overlap = dz;

    }


    cuboid1.position -= normal  * overlap;

    //normal components
    float u1_n = glm::dot(cuboid1.velocity, normal);
    float u2_n = 0.0f;

    float m1 = cuboid1.mass;
    float m2 = wallMass;

    float v1_n = (m1 * u1_n + m2 * u2_n - m2 *(u1_n - u2_n)) / (m1 + m2);
    
    //tangential velocity 
    glm::vec3 u1_t = cuboid1.velocity - u1_n * normal;

    
    cuboid1.velocity = u1_t  - u1_n * normal;
    Wall.velocity = glm::vec3(0.0f);
    
  





    


      

           
  }









          


          




           
           
           

           
           

      
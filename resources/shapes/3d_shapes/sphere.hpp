#pragma once
#include<glad/gl.h>
#include<GLFW/glfw3.h>
#include <glm/glm.hpp>
#include<cmath>
#include<vector>
#include <memory>

#include "../../../utils/vertex_struct.hpp"
#include "../../../utils/translation_struct.hpp"

#include "../../../Physics/physics.hpp"


const unsigned lon_segments = 128;
const unsigned lat_segments = 128;


class Sphere {

public:
  
unsigned int total_points = 2 * lon_segments * lat_segments;

const float rest_coeff = 0.4;

 float r;
 glm::vec3 centre = glm::vec3(0.0f);


 
 glm::vec3 translate = glm::vec3(0.0f);

 glm::vec3 velocity;
 


 glm::mat4 modelMatrix = glm::mat4(1.0f);

 std::unique_ptr<Physics> physics_engine;





Sphere(float, float, float, float, glm::vec3);

void init(std::vector<Vertex>&);

void applyPhysics(float dt);

void updatePos();










};
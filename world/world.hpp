#pragma once

#include <glm/glm.hpp>
#include <memory>

#include "../camera/camera.hpp"
#include "world_handler.hpp"










class Manage_Shapes;
class Camera;
struct GLFWwindow;
struct SpawnShape;
struct Coordinate;
class World {
   
    public:

    std::unique_ptr<WorldHandle> world_manager;

    std::unique_ptr<Camera> cam;
    
    glm::mat4 projection = glm::mat4(0.0f);

    
    void init(float);

    Coordinate run(GLFWwindow*, SpawnShape, float);
    
    ~World();
};
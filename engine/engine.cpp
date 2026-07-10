

// World
#include "../world/world.hpp"

// UI
#include "../ui/ui.hpp"

#include "engine.hpp"

#include "../utils/coordinate.hpp"


Engine::Engine(int window_w, int window_h) {

   Window_W = window_w;
   Window_H = window_h;

   ui = std::make_unique<Ui>(Window_W, Window_H);
   world = std::make_unique<World>();

}

Engine::~Engine() = default;

void Engine::init(float aspectRatio) {

    ui->init(aspectRatio);

    world->init(aspectRatio);

    SpawnShape noSpawn{

        ShapeType::Sphere,
        Vertex{0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
        glm::vec3(0.0f),
        0.0f, 0.0f, 0.0f, 0.0f,
        false};

        shape = noSpawn;

}

void Engine::run(GLFWwindow* Window, float dt) {

    

    glEnable(GL_DEPTH_TEST);
    Coordinate camCoord =  world->run(Window, shape, dt);

    //disable depth for ui
    glDisable(GL_DEPTH_TEST);
    shape  =  ui->run(Window, camCoord);

    

}
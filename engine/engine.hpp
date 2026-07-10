#pragma once
#include <memory>
#include "../utils/shape_spawn.hpp"



class Ui;
class World;
class SpawnShape;
struct GLFWwindow;
class Engine {

    public:
    int Window_W, Window_H;
    
    std::unique_ptr<Ui> ui;
    std::unique_ptr<World> world;

    SpawnShape shape;
    

    Engine(int, int);
    

    
    void init(float);


    void run(GLFWwindow*, float);

    ~Engine();

};
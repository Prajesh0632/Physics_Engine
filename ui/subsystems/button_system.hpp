#pragma once
#include <vector>
#include <map>
#include "../ui_system.hpp" 
#include "../components/button.hpp"

struct Vertex;

class ButtonSystem : public UiSystem
{

public:
   

    std::vector<Button> button_collections;
    std::map<ButtonFunction, bool> dialogbox_status;



    void create(float, float, float, float, float, float, ButtonFunction);
    
    void init_buffer();

    void update_buffer();

    void draw();

    void check_inputs(GLFWwindow*, int, int);

    void update();

    void display_dialogbox(Button&);
};

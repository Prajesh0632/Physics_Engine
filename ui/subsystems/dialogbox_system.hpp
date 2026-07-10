#pragma once
#include <map>
#include <vector>
#include "../ui_system.hpp"
#include "../components/dialog_box.hpp"
#include "../../utils/shape_spawn.hpp"




class DialogBox;

class DialogboxSystem : public UiSystem
{

public:
    
    std::vector<DialogBox> dialogbox_collections;


    void create(float, float, float, float, float, int, int, ButtonFunction);

    void init_buffer();

    void update_buffer();

    void draw();

    void check_inputs(GLFWwindow*, int, int);

    void update(std::map<ButtonFunction,bool>&); 

    void update_dialogBox_status(std::map<ButtonFunction,bool>&);

    SpawnShape parseShapeData(DialogBox*, ButtonFunction);

    SpawnShape check_shape_spawn_intent();


};
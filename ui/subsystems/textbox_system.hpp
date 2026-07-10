#pragma once 

#include "../ui_system.hpp"
#include "../components/text_box.hpp"
#include <vector>


class TextBoxSystem : public UiSystem {
  
    public:
      
    std::vector<TextBox> textbox_collections;


    
    void create(float, float, float, float, float, int, int);
    
    void init_buffer();

    void update_buffer();

    void draw();

    void check_inputs(GLFWwindow*, int, int);

    void update();




};
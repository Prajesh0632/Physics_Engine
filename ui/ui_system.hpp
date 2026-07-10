#pragma once 


#include "../resources/main_system.hpp"

class Button;
class TextBox;

class UiSystem : public System {
   
    public:

      void update_colors(Vertex*, Button*); 
      void update_colors_textbox(Vertex*, TextBox*);


      
      

      

};
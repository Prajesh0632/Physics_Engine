#pragma once 
#include <glad/gl.h>

#include <GLFW/glfw3.h>
#include <vector>
#include <memory>
#include "../../text/text_renderer.hpp"
#include "../../utils/button_functions_onclick.hpp"
#include "../subsystems/textbox_system.hpp"


class Vertex; 
class Button;
class TextBoxSystem;
class ButtonSystem;

class DialogBox {
     
    public:
      float x, y, z, w, h, window_W, window_H;
       
      std::unique_ptr<ButtonSystem> button_sys;
      std::unique_ptr<TextBoxSystem> textbox_sys;
      std::unique_ptr<TextRenderer> text_sys;


      bool isOnDisplay;
      std::unique_ptr<Button>closeButn;
      GLuint closeButnVAO, closeButnVBO;
      GLuint shaderProgram_closebutns;

      std::vector<Vertex>closeButn_vertices;
      
      ButtonFunction response;
      


      DialogBox(float, float, float, float, float, int, int, ButtonFunction);

      void init(std::vector<Vertex>&);

      void draw_closebutton();

      
      void update_closebutton();

      


};

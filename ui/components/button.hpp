#pragma once 
#include <glm/glm.hpp>
#include "../../utils/button_functions_onclick.hpp"

struct Vertex;
struct GLFWwindow;

class Button {
     
    public:
      float x, y, z, w, h;

      bool isClicked, wasClicked,  isOnHover;

       int type;

       ButtonFunction onClick;



      Button(float, float, float, float, float, int, ButtonFunction);

      void init(std::vector<Vertex>&);


      void check_click(GLFWwindow*, int, int);


      void check_hover(GLFWwindow*, int, int);


};
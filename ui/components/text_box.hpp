#pragma once
#include "../../text/text_renderer.hpp"
#include <string>
#include <memory>
#include <vector>
#include <unordered_map>
#include "../../resources/shapes/2d_shapes/rectangle.hpp"

struct GLFWwindow;
struct Vertex;
class TextBox {

    public:
     float x, y, z, w, h;
     int window_W, window_H;
     int prevTextCount;

     bool isOnFoucs;
     bool isOnHover;
     bool isClicked;
     bool wasClicked;
     bool isTextUpdated;
     

     std::string currentText;

     std::unique_ptr<TextRenderer>text_sys;

     TextBox(float, float, float, float, float, int, int);


     void init(std::vector<Vertex>&);
     
     void check_focus(GLFWwindow*, int, int);

     void check_click(GLFWwindow*, int, int);

     void check_hover(GLFWwindow*, int, int);

     void check_key_press(GLFWwindow*, int, int);

     void write_text();



    private:
     std::unordered_map<int, bool> keyWasPressed;
     bool is_key_just_pressed(GLFWwindow*, int);


};
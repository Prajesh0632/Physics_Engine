#include "text_box.hpp"
#include <iostream>


TextBox::TextBox(float _x, float _y, float _z, float _w, float _h, int win_W, int win_H) {
        
    x = _x;
    y = _y;
    z = _z;
    w = _w;
    h = _h;
    isClicked = false;
    isOnFoucs = false;
    wasClicked = false;
    isTextUpdated = false;
    currentText = "";
    window_W = win_W;
    window_H = win_H;
    prevTextCount = 0;


    
}



void TextBox::init(std::vector<Vertex>& vertices) {
     
    Rectangle rect(glm::vec3(x,y,z), w, h);
    rect.get_rectangle_vertex(vertices);

    text_sys = std::make_unique<TextRenderer>("text/universe.ttf",32,window_W,window_H);
    text_sys->init_freetype();
    
    

}

void TextBox::check_focus(GLFWwindow* window, int width, int height) {
           
    if(isClicked && isOnHover) {
        
        isOnFoucs = true;
    }

    if( glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS && !isOnHover) {
        isOnFoucs = false;
    }

      
}



void  TextBox::check_click(GLFWwindow* window, int width, int height) {

     bool pressed = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;

        bool currentClick = isOnHover && pressed;

        isClicked = currentClick && !wasClicked;
        wasClicked = currentClick;
     

}

void TextBox::check_hover(GLFWwindow* window, int width, int height) {
    
        double xPos, yPos;
        glfwGetCursorPos(window, &xPos, &yPos);
        xPos = ((2 * xPos) / width) - 1.0f;
        yPos = 1.0f - ((2 * yPos) / height);

        isOnHover = ((xPos >= x && xPos <= x + w) && (yPos <= y && yPos >= y - h));


}

void TextBox::check_key_press(GLFWwindow* window, int width, int height) {

       const int keys[] = {
            GLFW_KEY_0, GLFW_KEY_1, GLFW_KEY_2, GLFW_KEY_3, GLFW_KEY_4,
            GLFW_KEY_5, GLFW_KEY_6, GLFW_KEY_7, GLFW_KEY_8, GLFW_KEY_9,
            GLFW_KEY_MINUS, GLFW_KEY_KP_DECIMAL, GLFW_KEY_PERIOD, GLFW_KEY_BACKSPACE
       };

       if(!isOnFoucs) {
            for (int key : keys) {
                is_key_just_pressed(window, key);
            }
            return;
       }
      
       if(currentText.length() < 5) {


        if(is_key_just_pressed(window, GLFW_KEY_0)) currentText += '0';
       if(is_key_just_pressed(window, GLFW_KEY_1)) currentText += '1';
       if(is_key_just_pressed(window, GLFW_KEY_2)) currentText += '2';
       if(is_key_just_pressed(window, GLFW_KEY_3)) currentText += '3';
       if(is_key_just_pressed(window, GLFW_KEY_4)) currentText += '4';
       if(is_key_just_pressed(window, GLFW_KEY_5)) currentText += '5';
       if(is_key_just_pressed(window, GLFW_KEY_6)) currentText += '6';
       if(is_key_just_pressed(window, GLFW_KEY_7)) currentText += '7';
       if(is_key_just_pressed(window, GLFW_KEY_8)) currentText += '8';
       if(is_key_just_pressed(window, GLFW_KEY_9)) currentText += '9';
       if(is_key_just_pressed(window, GLFW_KEY_MINUS) && currentText.empty()) currentText += '-';

       if((is_key_just_pressed(window, GLFW_KEY_KP_DECIMAL) || is_key_just_pressed(window, GLFW_KEY_PERIOD))
          && !currentText.empty() && currentText.find('.') == std::string::npos) {
            currentText += '.';
       }

       }

       

       if(is_key_just_pressed(window, GLFW_KEY_BACKSPACE) && !currentText.empty()) currentText.pop_back();

       if(prevTextCount != currentText.length()) {
        isTextUpdated = true;
        prevTextCount = currentText.length();
       }

       else {
        isTextUpdated = false;
       }
}

bool TextBox::is_key_just_pressed(GLFWwindow* window, int key) {
    bool isPressedNow = glfwGetKey(window, key) == GLFW_PRESS;
    bool wasPressed = keyWasPressed[key];
    keyWasPressed[key] = isPressedNow;
    return isPressedNow && !wasPressed;
}


void TextBox::write_text() {
    
    if(isTextUpdated) text_sys->writeDynamicText(currentText,x + 0.1f / currentText.length() ,y - 0.08f);

    text_sys->draw();

}


 
#include "button.hpp"
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include "../../resources/shapes/2d_shapes/rectangle.hpp"
#include "../../utils/vertex_struct.hpp"

    Button::Button(float _x, float _y, float _z, float _w, float _h, int _type, ButtonFunction function)
    {

        x = _x;
        y = _y;
        z = _z;
        w = _w;
        h = _h;
        type = _type;
        isClicked = false;
        isOnHover = false;
        wasClicked = false;
        onClick = function;
    }

    void Button::init(std::vector<Vertex> &button_vertices)
    {

        glm::vec3 position = glm::vec3(x, y, z);
        Rectangle r(position, w, h);

        r.get_rectangle_vertex(button_vertices);
    }

    void Button::check_click(GLFWwindow *Window, int width, int height)
    {

        bool pressed = glfwGetMouseButton(Window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;

        bool currentClick = isOnHover && pressed;

        isClicked = currentClick && !wasClicked;
        wasClicked = currentClick;
    }

    void Button::check_hover(GLFWwindow *Window, int width, int height)
    {
        double xPos, yPos;
        glfwGetCursorPos(Window, &xPos, &yPos);
        xPos = ((2 * xPos) / width) - 1.0f;
        yPos = 1.0f - ((2 * yPos) / height);

        isOnHover = ((xPos >= x && xPos <= x + w) && (yPos <= y && yPos >= y - h));
    }

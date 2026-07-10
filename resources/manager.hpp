#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "shapes/3d_shapes/sphere.hpp"
#include "floor.hpp"

#include "../utils/vertex_struct.hpp"

class Manage_Shapes
{

public:
    Manage_Shapes() {}
    virtual ~Manage_Shapes() = default;

   
    

    // virtual functions for ui manager
    virtual void create_button(float, float, float, float, float, int) {}
    virtual void create_dialog_box(float, float, float, float, float, int, int) {}
    virtual void draw_buttons() {}
    virtual void draw_dialogbox() {}
    virtual void check_input_buttons(GLFWwindow*, int, int) {}
    virtual void check_input_dialogbox(GLFWwindow*, int, int) {}
    virtual void update_buttons(){} 
    virtual void update_dialogbox(){}
    

    // virtual functions for world manager
    virtual void create_sphere(float, float, float, float) {}
    virtual void create_floor(float, float, float, float, float) {}
    virtual void sphere_physics() {}
    virtual void draw_sphere(const glm::mat4 &, const glm::mat4 &) {}
    virtual void draw_floor(const glm::mat4 &, const glm::mat4 &) {}
};

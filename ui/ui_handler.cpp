#include <vector>
#include <glm/glm.hpp>
#include "subsystems/button_system.hpp"
#include "subsystems/dialogbox_system.hpp"
#include "subsystems/textbox_system.hpp"

#include "ui_handler.hpp"


    UiHandle::UiHandle()
    {

        button_sys = std::make_unique<ButtonSystem>();
        dialogbox_sys = std::make_unique<DialogboxSystem>();
        textbox_sys = std::make_unique<TextBoxSystem>();
    }

    void UiHandle::create_button(float x, float y, float z, float w, float h, int type, ButtonFunction function)
    {

        button_sys->create(x, y, z, w, h, type, function);
    }

    void UiHandle::create_dialog_box(float x, float y, float z, float w, float h, int win_W, int win_H, ButtonFunction function)
    {

        dialogbox_sys->create(x, y, z, w, h, win_W, win_H, function);
        button_sys->dialogbox_status[function] = false;

    }

    void UiHandle::create_text_box(float x, float y, float z, float w, float h, int win_W, int win_H) {
       
        textbox_sys->create(x,y,z,w,h, win_W, win_H);


    }

    void UiHandle::draw_buttons()
    {

        button_sys->draw();
    }

    void UiHandle::draw_dialogbox()
    {

        dialogbox_sys->draw();
    }

    void UiHandle::draw_textbox() {
        
        textbox_sys->draw();
    }

    void UiHandle::check_input_buttons(GLFWwindow *Window, int width, int height)
    {

        button_sys->check_inputs(Window, width, height);
    }

    void UiHandle::check_input_dialogbox(GLFWwindow *Window, int width, int height)
    {

        dialogbox_sys->check_inputs(Window, width, height);
    }

      void UiHandle::check_input_textbox(GLFWwindow *Window, int width, int height)
    {

        textbox_sys->check_inputs(Window, width, height);
    }

    void UiHandle::update_buttons()
    {

        button_sys->update();
    }

    void UiHandle::update_dialogbox()
    {

        dialogbox_sys->update(button_sys->dialogbox_status);
    }

    void UiHandle::update_textbox() {

        textbox_sys->update();
    }



    SpawnShape UiHandle::check_spawn_intent() {
        return dialogbox_sys->check_shape_spawn_intent();
    }
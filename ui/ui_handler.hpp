#pragma once
#include <memory>
#include "../resources/manager.hpp"
#include "../utils/button_functions_onclick.hpp"

class ButtonSystem;
class DialogboxSystem;
class TextBoxSystem;
struct SpawnShape;
class UiHandle : public Manage_Shapes
{

public:
    std::unique_ptr<ButtonSystem> button_sys;
    std::unique_ptr<DialogboxSystem> dialogbox_sys;
    std::unique_ptr<TextBoxSystem> textbox_sys;


    UiHandle();

    void create_button(float, float, float, float, float, int, ButtonFunction);

    void create_dialog_box(float, float, float, float, float, int, int, ButtonFunction);

    void create_text_box(float, float, float, float, float, int, int);

    void draw_buttons();

    void draw_dialogbox();

    void draw_textbox();

    void check_input_buttons(GLFWwindow *, int, int);

    void check_input_dialogbox(GLFWwindow *, int, int);

    void check_input_textbox(GLFWwindow *, int, int);

    void update_buttons();

    void update_dialogbox();

    void update_textbox();

    SpawnShape check_spawn_intent();
};

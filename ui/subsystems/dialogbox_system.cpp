#include "../components/button.hpp"
#include "../components/dialog_box.hpp"
#include "button_system.hpp"
#include "dialogbox_system.hpp"
#include "../../shaders/lists/ui_vertex.hpp"
#include "../../shaders/lists/ui_fragment.hpp"
#include <string>
#include <stdexcept>
using namespace std;

void DialogboxSystem::create(float x, float y, float z, float w, float h, int win_W, int win_H, ButtonFunction function)
{

    dialogbox_collections.emplace_back(x, y, z, w, h, win_W, win_H, function);
    dialogbox_collections.back().init(vertices);

    if (dialogbox_collections.size() == 1)
        init_buffer();
    else
        update_buffer();
}

void DialogboxSystem::init_buffer()
{

    vertexShader_source = vertexShaderSource_ui;
    fragmentShader_source = fragmentShaderSource_ui;

    UiSystem::init_buffer();
}

void DialogboxSystem::update_buffer()
{

    UiSystem::update_buffer();
}

void DialogboxSystem::draw()
{

    glUseProgram(shaderProgram);

    int offset = 0;
    glBindVertexArray(VAO);

    for (auto &dialogbox : dialogbox_collections)
    {
        
        if (dialogbox.isOnDisplay)
        {

            glDrawArrays(GL_TRIANGLES, offset, 6);
            dialogbox.draw_closebutton();
        }

        offset += 6;
    }
}

// close button and buttons in dialog boxes presses
void DialogboxSystem::check_inputs(GLFWwindow *Window, int width, int height)
{

    for (auto &dialogbox : dialogbox_collections)
    {

        if (!dialogbox.isOnDisplay)
            continue;

        // checking inputs for buttons in dialogbox
        dialogbox.button_sys->check_inputs(Window, width, height);
        dialogbox.textbox_sys->check_inputs(Window, width, height);

        dialogbox.closeButn->check_hover(Window, width, height);
        dialogbox.closeButn->check_click(Window, width, height);
    }
}

void DialogboxSystem::update(std::map<ButtonFunction, bool> &dialogbox_status)
{

    // handle close button logic first
    for (auto &dialogbox : dialogbox_collections)
    {

        if (dialogbox.closeButn->isClicked && dialogbox.isOnDisplay)
        {

            dialogbox.isOnDisplay = false;
            dialogbox_status[dialogbox.response] = false;

            // reset close buttons
            dialogbox.closeButn->isClicked = false;
            dialogbox.closeButn->isOnHover = false;
        }

        dialogbox.update_closebutton();
    }

    // check if any of the buttons inside a dialog box is pressed
    update_dialogBox_status(dialogbox_status);

    int index = 0;
    for (auto &dialogbox : dialogbox_collections)
    {

        if (dialogbox_status[dialogbox.response])
        {

            dialogbox.isOnDisplay = true;
        }

        for (auto &vertex : dialogbox.closeButn_vertices)
        {

            UiSystem::update_colors(&vertex, dialogbox.closeButn.get());
        }

        // updating buttons, text boxes and close buttons
        dialogbox.button_sys->update();
        dialogbox.textbox_sys->update();

        index++;
    }

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, vertices.size() * sizeof(Vertex), vertices.data());
}



void DialogboxSystem::update_dialogBox_status(std::map<ButtonFunction, bool> &dialogbox_status)
{

    ButtonFunction openDialogBox = none;

    // to check for inputs of button inside the dialogbox
    for (auto &dialogbox : dialogbox_collections)
    {

        if (!dialogbox.isOnDisplay)
            continue;

        for (auto &butns : dialogbox.button_sys->button_collections)
        {
            if (butns.isClicked && dialogbox_status.find(butns.onClick) != dialogbox_status.end())
            {

                dialogbox_status[butns.onClick] = true;
                openDialogBox = butns.onClick;
            }
        }
    }

    // close every dialog box except one
    if (openDialogBox != none)
    {

        for (auto &dialogBox : dialogbox_collections)
        {
            if (dialogBox.response != openDialogBox)
            {
                dialogBox.isOnDisplay = false;
                dialogbox_status[dialogBox.response] = false;
            }
        }
    }
}

SpawnShape DialogboxSystem::check_shape_spawn_intent()
{

    SpawnShape noSpawn{
        ShapeType::Sphere,
        Vertex{0, 0, 0, 1, 1, 1, 1},
        glm::vec3(0.0f),
        0.0f, 0.0f, 0.0f, 0.0f,
        false};

    DialogBox *activeDialogbox = nullptr;
    ButtonFunction onClickFunction = none;

    // get current active dialog =box
    for (auto &dialogbox : dialogbox_collections)
    {

        if (dialogbox.isOnDisplay)
        {
            activeDialogbox = &dialogbox;
            break;
        }
    }

    if (!activeDialogbox)
        return noSpawn;

    // check whether the spawn button is pressed or not

    for (auto &butns : activeDialogbox->button_sys->button_collections)
    {

        if (butns.isClicked && (butns.onClick == spawn_sphere || butns.onClick == spawn_cuboid || butns.onClick == spawn_wall))
        {
            onClickFunction = butns.onClick;
            break;
        }
    }

    if (onClickFunction == none)
        return noSpawn;

    return parseShapeData(activeDialogbox, onClickFunction);
}

SpawnShape DialogboxSystem::parseShapeData(DialogBox *currentActive, ButtonFunction onClickFunction)
{
    SpawnShape noSpawn{

        ShapeType::Sphere,
        Vertex{0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
        glm::vec3(0.0f),
        0.0f, 0.0f, 0.0f, 0.0f,
        false};

    if (!currentActive)
        return noSpawn;

    auto &t = currentActive->textbox_sys->textbox_collections;

    float x = 0, y = 0, z = 0, l = 0, w = 0, h = 0, r = 0, vx = 0, vy = 0, vz = 0;
    ShapeType shape = ShapeType::Sphere;

    try
    {

        if (onClickFunction == spawn_sphere)
        {

            shape = ShapeType::Sphere;

            x = std::stof(t[0].currentText);
            y = std::stof(t[1].currentText);
            z = std::stof(t[2].currentText);

            r = std::stof(t[3].currentText);
            vx = std::stof(t[4].currentText);
            vy = std::stof(t[5].currentText);
            vz = std::stof(t[6].currentText);
        }
        else if (onClickFunction == spawn_cuboid)
        {

            shape = ShapeType::Cuboid;
            
            x = std::stof(t[0].currentText);
            y = std::stof(t[1].currentText);
            z = std::stof(t[2].currentText);


            l = std::stof(t[3].currentText);
            w = std::stof(t[4].currentText);
            h = std::stof(t[5].currentText);
            vx = std::stof(t[6].currentText);
            vy = std::stof(t[7].currentText);
            vz = std::stof(t[8].currentText);
        }

        else if (onClickFunction == spawn_wall)
        {

            x = std::stof(t[0].currentText);
            y = -1.0f + h / 2; // fixed at the ground
            z = std::stof(t[1].currentText);


            shape = ShapeType::Wall;
            l = std::stof(t[2].currentText);
            w = std::stof(t[3].currentText);
            h = std::stof(t[4].currentText);
            
        }
        else
        {
            return noSpawn;
        }
    }
    catch (...)
    {
        return noSpawn;
    }

    return SpawnShape{
        shape,
        Vertex{x, y, z, 1.0f, 1.0f, 1.0f, 1.0f},
        glm::vec3(vx, vy, vz),
        r, l, w, h,
        true};
}

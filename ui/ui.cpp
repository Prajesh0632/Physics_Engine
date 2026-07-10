#include <memory>
#include "ui_handler.hpp"
#include "subsystems/button_system.hpp"
#include "subsystems/dialogbox_system.hpp"
#include "subsystems/textbox_system.hpp"
#include "../utils/coordinate.hpp"
#include "ui.hpp"
#include <string>
#include <sstream>
#include <iomanip>






    Ui::Ui(int w, int h)
    {
        screen_width = w;
        screen_height = h;
    }

    Ui::~Ui() = default;

    // initialize the ui
    void Ui::init(float aspectRatio)
    {

        // UI Manager
        ui_manager = std::make_unique<UiHandle>();
        text_manager = std::make_unique<TextRenderer>("text/universe.ttf",32,screen_width,screen_height);
        text_manager->init_freetype();


        dyanmic_text_manager = std::make_unique<TextRenderer>("text/universe.ttf",32,screen_width,screen_height);
        dyanmic_text_manager->init_freetype();


          
       

        


        // Buttons Creation
        ui_manager->create_button(-0.95f, 0.95f, 0.0f, 0.2f, 0.15f, 0, open_shape_collections_dialog);
        text_manager->writeText("Spawn", -0.9f, 0.85f);




        // Shape Collection Dialog Box
        ui_manager->create_dialog_box(-0.3f, 0.3f, 0.0f, 0.7f, 0.7f, screen_width, screen_height, open_shape_collections_dialog);
        auto& dlg = ui_manager->dialogbox_sys->dialogbox_collections[0];
        dlg.button_sys->create(dlg.x + 0.1f, dlg.y - 0.11f, 0.0f, 0.5f, 0.15f, 1, open_sphere_dialog);
        dlg.text_sys->writeText("Sphere",dlg.x + 0.3f , dlg.y - 0.2f);
        dlg.button_sys->create(dlg.x + 0.1f, dlg.y - 0.30f, 0.0f, 0.5f, 0.15f, 1, open_cuboid_dialog);
        dlg.text_sys->writeText("Cuboid",dlg.x + 0.3f , dlg.y - 0.4f);
        dlg.button_sys->create(dlg.x + 0.1f, dlg.y - 0.49f, 0.0f, 0.5f, 0.15f, 1, open_wall_dialog);
        dlg.text_sys->writeText("Wall",dlg.x + 0.32f , dlg.y - 0.58f);









        //Sphere Creation DialogBox
        ui_manager->create_dialog_box(-0.3f, 0.5f, 0.0f, 0.8f, 1.0f, screen_width, screen_height, open_sphere_dialog);
        auto& dlg1 = ui_manager->dialogbox_sys->dialogbox_collections[1];
        dlg1.text_sys->writeText("Sphere",dlg1.x + dlg1.w/2 - 0.05f ,  dlg1.y - 0.07f);
        dlg1.textbox_sys->create(dlg1.x + 0.12f, dlg1.y - 0.2f, 0.0f, 0.15f, 0.12f, screen_width, screen_height);
        dlg1.text_sys->writeText("X",dlg1.x + 0.19f ,  dlg1.y - 0.18f);
        dlg1.textbox_sys->create(dlg1.x + 0.32f, dlg1.y - 0.2f, 0.0f, 0.15f, 0.12f, screen_width, screen_height);
        dlg1.text_sys->writeText("Y",dlg1.x + 0.38f ,  dlg1.y - 0.18f);
        dlg1.textbox_sys->create(dlg1.x + 0.52f, dlg1.y - 0.2f, 0.0f, 0.15f, 0.12f, screen_width, screen_height);
        dlg1.text_sys->writeText("Z",dlg1.x + 0.58f ,  dlg1.y - 0.18f);
        dlg1.textbox_sys->create(dlg1.x + 0.32f, dlg1.y - 0.44f, 0.0f, 0.15f, 0.12f, screen_width, screen_height);
        dlg1.text_sys->writeText("Radius",dlg1.x + 0.345f ,  dlg1.y - 0.42f);
        dlg1.textbox_sys->create(dlg1.x + 0.12f, dlg1.y - 0.68f, 0.0f, 0.15f, 0.12f, screen_width, screen_height);
        dlg1.text_sys->writeText("Vx",dlg1.x + 0.19f ,  dlg1.y - 0.66f);
        dlg1.textbox_sys->create(dlg1.x + 0.32f, dlg1.y - 0.68f, 0.0f, 0.15f, 0.12f, screen_width, screen_height);
        dlg1.text_sys->writeText("Vy",dlg1.x + 0.38f ,  dlg1.y - 0.66f);
        dlg1.textbox_sys->create(dlg1.x + 0.52f, dlg1.y - 0.68f, 0.0f, 0.15f, 0.12f, screen_width, screen_height);
        dlg1.text_sys->writeText("Vz",dlg1.x + 0.58f ,  dlg1.y - 0.66f);
        dlg1.button_sys->create(dlg1.x + dlg1.w/2 - 0.10f , dlg1.y - dlg1.h + 0.15f, 0.0f, 0.2f, 0.12f, 1, spawn_sphere);
        dlg1.text_sys->writeText("Spawn",dlg1.x + dlg1.w/2 - 0.05f ,  dlg1.y - dlg1.h + 0.06f);




        //Cuboid Creation DialogBox
        ui_manager->create_dialog_box(-0.3f, 0.5f, 0.0f, 0.8f, 1.0f, screen_width, screen_height, open_cuboid_dialog);
        auto& dlg2 = ui_manager->dialogbox_sys->dialogbox_collections[2];
        dlg2.text_sys->writeText("Cuboid",dlg2.x + dlg2.w/2 - 0.05f ,  dlg2.y - 0.07f);
        dlg2.textbox_sys->create(dlg2.x + 0.12f, dlg2.y - 0.2f, 0.0f, 0.15f, 0.12f, screen_width, screen_height);
        dlg2.text_sys->writeText("X",dlg2.x + 0.19f ,  dlg2.y - 0.18f);
        dlg2.textbox_sys->create(dlg2.x + 0.32f, dlg2.y - 0.2f, 0.0f, 0.15f, 0.12f, screen_width, screen_height);
        dlg2.text_sys->writeText("Y",dlg2.x + 0.38f ,  dlg2.y - 0.18f);
        dlg2.textbox_sys->create(dlg2.x + 0.52f, dlg2.y - 0.2f, 0.0f, 0.15f, 0.12f, screen_width, screen_height);
        dlg2.text_sys->writeText("Z",dlg2.x + 0.58f ,  dlg2.y - 0.18f);
        dlg2.textbox_sys->create(dlg2.x + 0.12f, dlg2.y - 0.44f, 0.0f, 0.15f, 0.12f, screen_width, screen_height);
        dlg2.text_sys->writeText("Length",dlg2.x + 0.14f ,  dlg2.y - 0.42f);
        dlg2.textbox_sys->create(dlg2.x + 0.32f, dlg2.y - 0.44f, 0.0f, 0.15f, 0.12f, screen_width, screen_height);
        dlg2.text_sys->writeText("Width",dlg2.x + 0.35f   ,  dlg2.y - 0.42f);
        dlg2.textbox_sys->create(dlg2.x + 0.52f, dlg2.y - 0.44f, 0.0f, 0.15f, 0.12f, screen_width, screen_height);
        dlg2.text_sys->writeText("Height",dlg2.x + 0.54f ,  dlg2.y - 0.42f);
        dlg2.textbox_sys->create(dlg2.x + 0.12f, dlg2.y - 0.68f, 0.0f, 0.15f, 0.12f, screen_width, screen_height);
        dlg2.text_sys->writeText("Vx",dlg2.x + 0.19f ,  dlg2.y - 0.66f);
        dlg2.textbox_sys->create(dlg2.x + 0.32f, dlg2.y - 0.68f, 0.0f, 0.15f, 0.12f, screen_width, screen_height);
        dlg2.text_sys->writeText("Vy",dlg2.x + 0.38f ,  dlg2.y - 0.66f);
        dlg2.textbox_sys->create(dlg2.x + 0.52f, dlg2.y - 0.68f, 0.0f, 0.15f, 0.12f, screen_width, screen_height);
        dlg2.text_sys->writeText("Vz",dlg2.x + 0.58f ,  dlg2.y - 0.66f);
        dlg2.button_sys->create(dlg2.x + dlg2.w/2 - 0.10f , dlg2.y - dlg2.h + 0.15f, 0.0f, 0.2f, 0.12f, 1, spawn_cuboid);
        dlg2.text_sys->writeText("Spawn",dlg2.x + dlg2.w/2 - 0.05f ,  dlg2.y - dlg2.h + 0.06f);



        //Wall Creation DialogBox
        ui_manager->create_dialog_box(-0.3f, 0.5f, 0.0f, 0.8f, 1.0f, screen_width, screen_height, open_wall_dialog);
        auto& dlg3 = ui_manager->dialogbox_sys->dialogbox_collections[3];
        dlg3.text_sys->writeText("Wall",dlg3.x + dlg3.w/2 - 0.05f ,  dlg3.y - 0.07f);
        dlg3.textbox_sys->create(dlg3.x + 0.12f, dlg3.y - 0.2f, 0.0f, 0.15f, 0.12f, screen_width, screen_height);
        dlg3.text_sys->writeText("X",dlg3.x + 0.19f ,  dlg3.y - 0.18f);
        dlg3.textbox_sys->create(dlg3.x + 0.52f, dlg3.y - 0.2f, 0.0f, 0.15f, 0.12f, screen_width, screen_height);
        dlg3.text_sys->writeText("Z",dlg3.x + 0.58f ,  dlg3.y - 0.18f);
        dlg3.textbox_sys->create(dlg3.x + 0.12f, dlg3.y - 0.44f, 0.0f, 0.15f, 0.12f, screen_width, screen_height);
        dlg3.text_sys->writeText("Length",dlg3.x + 0.14f ,  dlg3.y - 0.42f);
        dlg3.textbox_sys->create(dlg3.x + 0.32f, dlg3.y - 0.44f, 0.0f, 0.15f, 0.12f, screen_width, screen_height);
        dlg3.text_sys->writeText("Width",dlg3.x + 0.35f   ,  dlg3.y - 0.42f);
        dlg3.textbox_sys->create(dlg3.x + 0.52f, dlg3.y - 0.44f, 0.0f, 0.15f, 0.12f, screen_width, screen_height);
        dlg3.text_sys->writeText("Height",dlg3.x + 0.54f ,  dlg3.y - 0.42f);
        dlg3.button_sys->create(dlg3.x + dlg3.w/2 - 0.10f , dlg3.y - dlg3.h + 0.15f, 0.0f, 0.2f, 0.12f, 1, spawn_wall);
        dlg3.text_sys->writeText("Spawn",dlg3.x + dlg3.w/2 - 0.05f ,  dlg3.y - dlg3.h + 0.06f);






       
    
        
     
        

        
    }

    // run the ui
    SpawnShape Ui::run(GLFWwindow *Window, Coordinate camCoord)
    {

        
        

        ui_manager->check_input_buttons(Window, screen_width, screen_height);
        ui_manager->update_buttons();
        ui_manager->draw_buttons();
        text_manager->draw();

        

        ui_manager->check_input_textbox(Window, screen_width, screen_height);
        ui_manager->update_textbox();
        ui_manager->draw_textbox();


        ui_manager->check_input_dialogbox(Window, screen_width, screen_height);
        ui_manager->update_dialogbox();
        ui_manager->draw_dialogbox();


        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2);
        oss << "x: " << camCoord.x << " y: " << camCoord.y << " z: " << camCoord.z;
        std::string camPos = oss.str();
        dyanmic_text_manager->writeDynamicText(camPos, -0.8f, 0.4f);
        dyanmic_text_manager->draw();




        SpawnShape shape = ui_manager->check_spawn_intent();







        return shape;
        



    }

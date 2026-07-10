#pragma once

struct GLFWwindow;
class UiHandle;
class TextRenderer;
class Coordinate;
class Ui {
   
    public:

    int screen_width, screen_height;

    std::unique_ptr<UiHandle> ui_manager;

    std::unique_ptr<TextRenderer> text_manager;

        std::unique_ptr<TextRenderer> dyanmic_text_manager;


    bool camCoordinit = false;
    


      
    Ui(int, int);
    

    
   
    void init(float);
    
    SpawnShape run(GLFWwindow*, Coordinate);

    ~Ui();

};
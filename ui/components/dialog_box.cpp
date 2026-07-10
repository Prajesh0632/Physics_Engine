#include <memory>
#include "dialog_box.hpp"
#include "button.hpp"
#include "../../utils/generate_attribute_objects.hpp"
#include "../../utils/vertex_struct.hpp"
#include "../../shaders/create/generate.hpp"
#include "../../shaders/lists/ui_fragment.hpp"
#include "../../shaders/lists/ui_vertex.hpp"
#include "../subsystems/button_system.hpp"
#include "../subsystems/textbox_system.hpp"

#include "../../resources/shapes/2d_shapes/rectangle.hpp"

    DialogBox::DialogBox(float _x, float _y, float _z, float _w, float _h, int window_width, int window_height, ButtonFunction function) {
          
        x = _x;
        y = _y;
        z = _z;
        w = _w;
        h = _h;
        window_W = window_width;
        window_H = window_height;
        isOnDisplay = false;

        text_sys = std::make_unique<TextRenderer>("text/universe.ttf",32,window_W,window_H);

       response = function;
        


        
      }


      void DialogBox::init(std::vector<Vertex>& vertices) {

        text_sys->init_freetype();
        glm::vec3 position = glm::vec3(x,y,z);
        Rectangle r(position, w, h);
        r.get_rectangle_vertex(vertices);



        closeButn = std::make_unique<Button>(x + w - 0.1f , y , 0.0f, 0.1f, 0.1f, -1, none);
        text_sys->writeText("X",x + w - 0.06f , y - 0.08);

        closeButn->init(closeButn_vertices);
              
        Atribute_Buffer_Create atrib_object;
        Shader_Create shader_object;

        atrib_object.generate(closeButnVAO,closeButnVBO, closeButn_vertices.data(), closeButn_vertices.size() * sizeof(Vertex), GL_STATIC_DRAW);
        
        shaderProgram_closebutns = glCreateProgram();
        shader_object.generate(GL_VERTEX_SHADER, vertexShaderSource_ui, shaderProgram_closebutns);
        shader_object.generate(GL_FRAGMENT_SHADER, fragmentShaderSource_ui, shaderProgram_closebutns);
        glLinkProgram(shaderProgram_closebutns);

        
        button_sys = std::make_unique<ButtonSystem>();
        
        textbox_sys = std::make_unique<TextBoxSystem>();


        

      }

      void DialogBox::draw_closebutton() {
        
        glUseProgram(shaderProgram_closebutns);
        glBindVertexArray(closeButnVAO);
        glDrawArrays(GL_TRIANGLES, 0, closeButn_vertices.size());

        button_sys->draw();
        text_sys->draw();
        textbox_sys->draw();
        

      }

      

      

      
      

      void DialogBox::update_closebutton() {
         
        glBindBuffer(GL_ARRAY_BUFFER, closeButnVBO);
        glBufferSubData(GL_ARRAY_BUFFER, 0, closeButn_vertices.size()*sizeof(Vertex), closeButn_vertices.data());

      }


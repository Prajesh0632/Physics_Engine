#pragma once 

#include <glad/gl.h>
#include <vector>
#include <string>
#include "../utils/vertex_struct.hpp"
#include "../utils/generate_attribute_objects.hpp"
#include "../shaders/create/generate.hpp"


 
class System {
   
    public:
      std::vector<Vertex>vertices;

      GLuint VAO, VBO;
      GLuint shaderProgram;

      std::string vertexShader_source, fragmentShader_source;

      


    // VAO and VBO creation object
    Atribute_Buffer_Create attrb_object;

    // Shader Creating, Attaching, Compiling and Deleting  object
    Shader_Create shader_object;

      
     ~System();
       
      void create(){}
      void draw(){}
      void check_inputs(){}
      void update(){}


      void init_buffer();


       void update_buffer();

      Vertex* get_buffer_data();

      GLuint64 get_buffer_size();

      


      


      
      

      

};

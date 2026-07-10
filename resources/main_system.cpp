 #include "main_system.hpp"

 void System::init_buffer() {

        attrb_object.generate(VAO, VBO ,get_buffer_data(), get_buffer_size(),GL_STATIC_DRAW);

        //Shader Program 
        shaderProgram = glCreateProgram();
        shader_object.generate(GL_VERTEX_SHADER, vertexShader_source, shaderProgram);
        shader_object.generate(GL_FRAGMENT_SHADER, fragmentShader_source, shaderProgram);
        glLinkProgram(shaderProgram);

      } 


       void System::update_buffer() {

        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, get_buffer_size(), get_buffer_data(), GL_STATIC_DRAW);
    }


      Vertex* System::get_buffer_data() {
           
        return vertices.data();

      }

      GLuint64 System::get_buffer_size() {
         
        return vertices.size() * sizeof(Vertex);
         
      }

      System::~System() {
        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
        glDeleteProgram(shaderProgram);
     }

      


      


      
      

      

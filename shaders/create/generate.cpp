#include<glad/gl.h>
#include<GLFW/glfw3.h>
#include "generate.hpp"
 


 void Shader_Create::generate(GLenum shaderType, const std::string shaderSource, GLuint shaderProgram) {

          GLuint shader = glCreateShader(shaderType);
          const char* source = shaderSource.c_str();

          glShaderSource(shader, 1, &source, nullptr);
          glCompileShader(shader);
          glAttachShader(shaderProgram, shader);
          glDeleteShader(shader);

       }

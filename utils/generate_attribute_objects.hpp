#pragma once


#include<glad/gl.h>
#include<GLFW/glfw3.h>


#include "vertex_struct.hpp"




class Atribute_Buffer_Create{
 
    public:

       void generate(GLuint&, GLuint&, Vertex*, GLuint64,  GLuint);
};
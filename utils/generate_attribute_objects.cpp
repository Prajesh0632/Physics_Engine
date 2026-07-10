#include "generate_attribute_objects.hpp"

       void Atribute_Buffer_Create::generate(GLuint& VAO, GLuint& VBO, Vertex* position, GLuint64 size,  GLuint drawType) {
               
            
     

            glGenVertexArrays(1,&VAO);
            glBindVertexArray(VAO);

            glGenBuffers(1, &VBO);
            glBindBuffer(GL_ARRAY_BUFFER, VBO);
            glBufferData(GL_ARRAY_BUFFER,size,position, drawType);

            glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)0);
            glEnableVertexAttribArray(0);

            glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE,  sizeof(Vertex), (void *)(3 * sizeof(float)));
            glEnableVertexAttribArray(1);
            

       }
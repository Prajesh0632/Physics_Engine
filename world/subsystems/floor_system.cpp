#include "floor_system.hpp"

void FloorSystem::create(float x, float y, float z, float l, float w)
    {

        floor_collections.emplace_back(x, y, z, l, w, vertices);
        
        if(floor_collections.size() == 1) init_buffer();
        else update_buffer();
    }



    void FloorSystem::init_buffer() {


        vertexShader_source = vertexShaderSource_floor;
        fragmentShader_source = fragmentShaderSource_floor;

       
        WorldSystem::init_buffer();
        
        projection_loc_shader = glGetUniformLocation(shaderProgram, "projection"); 
        camera_loc_shader     = glGetUniformLocation(shaderProgram, "camera");

    }

    void FloorSystem::update_buffer() {

        WorldSystem::update_buffer();
    }



    void FloorSystem::draw(const glm::mat4 &projection_matrix, const glm::mat4 &view_matrix) {

        glBindVertexArray(VAO);
        glUseProgram(shaderProgram);

        for (auto &floor : floor_collections)
        {

            glUniformMatrix4fv(projection_loc_shader, 1, GL_FALSE, glm::value_ptr(projection_matrix));
            glUniformMatrix4fv(camera_loc_shader, 1, GL_FALSE, glm::value_ptr(view_matrix));
            floor.draw();
        }
    }
    
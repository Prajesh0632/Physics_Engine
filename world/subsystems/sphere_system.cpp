#include "sphere_system.hpp"

#include "../../shaders/lists/vertex.hpp"
#include "../../shaders/lists/fragment.hpp"


void SphereSystem::create(float x, float y, float z, float r, glm::vec3 vel)
    {

       sphere_collections.emplace_back(x, y, z, r, vel);
       sphere_collections.back().init(vertices);
       
       if(sphere_collections.size() == 1) init_buffer();
       else update_buffer();



    }


    void SphereSystem::init_buffer() {


        vertexShader_source = vertexShaderSource;
        fragmentShader_source = fragmentShaderSource;


        WorldSystem::init_buffer();

        projection_loc_shader = glGetUniformLocation(shaderProgram, "projection"); 
        camera_loc_shader     = glGetUniformLocation(shaderProgram, "camera");
        model_loc_shader      = glGetUniformLocation(shaderProgram, "model");

    }

    void SphereSystem::update_buffer() {

        WorldSystem::update_buffer();
    }



    void SphereSystem::draw(const glm::mat4 &projection_matrix, const glm::mat4 &view_matrix) {

        glUseProgram(shaderProgram);
        glBindVertexArray(VAO);
        
         int offset = 0;

        

        for (auto &sphere : sphere_collections)
        {
            glUniformMatrix4fv(projection_loc_shader, 1, GL_FALSE, glm::value_ptr(projection_matrix));
            glUniformMatrix4fv(camera_loc_shader, 1, GL_FALSE, glm::value_ptr(view_matrix));
            glUniformMatrix4fv(model_loc_shader, 1, GL_FALSE, glm::value_ptr(sphere.modelMatrix));
            glDrawArrays(GL_TRIANGLE_STRIP, offset, (sphere.total_points));

            offset += sphere.total_points;
        }

    }



     void SphereSystem::physics(float dt)
    {

        for (auto &sphere : sphere_collections)
        {
            sphere.applyPhysics(dt);
            sphere.updatePos();
        }
    }
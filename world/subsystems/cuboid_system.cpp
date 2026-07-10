#include "cuboid_system.hpp"

#include "../../shaders/lists/vertex.hpp"
#include "../../shaders/lists/fragment.hpp"


void CuboidSystem::create(float x, float y, float z, float l, float w, float h, glm::vec3 vel)
    {

       cuboid_collections.emplace_back(x, y, z, l, w, h, vel);
       cuboid_collections.back().init(vertices);
       
       if(cuboid_collections.size() == 1) init_buffer();
       else update_buffer();



    }


    void CuboidSystem::init_buffer() {


        vertexShader_source = vertexShaderSource;
        fragmentShader_source = fragmentShaderSource;


        WorldSystem::init_buffer();

        projection_loc_shader = glGetUniformLocation(shaderProgram, "projection"); 
        camera_loc_shader     = glGetUniformLocation(shaderProgram, "camera");
        model_loc_shader      = glGetUniformLocation(shaderProgram, "model");

    }

    void CuboidSystem::update_buffer() {

        WorldSystem::update_buffer();
    }



    void CuboidSystem::draw(const glm::mat4 &projection_matrix, const glm::mat4 &view_matrix) {

        glUseProgram(shaderProgram);
        glBindVertexArray(VAO);
        
         int offset = 0;

        

        for (auto &cuboid : cuboid_collections)
        {
            glUniformMatrix4fv(projection_loc_shader, 1, GL_FALSE, glm::value_ptr(projection_matrix));
            glUniformMatrix4fv(camera_loc_shader, 1, GL_FALSE, glm::value_ptr(view_matrix));
            glUniformMatrix4fv(model_loc_shader, 1, GL_FALSE, glm::value_ptr(cuboid.modelMatrix));
            glDrawArrays(GL_TRIANGLES, offset, (cuboid.total_points));

            offset += cuboid.total_points;
        }

    }



     void CuboidSystem::physics(float dt)
    {

        for (auto &cuboid : cuboid_collections)
        {
            cuboid.applyPhysics(dt);
            cuboid.updatePos();
        }
    }
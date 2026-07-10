#include "button_system.hpp"
#include "../components/button.hpp"
#include "../../shaders/lists/ui_vertex.hpp"
#include "../../shaders/lists/ui_fragment.hpp"

    void ButtonSystem::create(float x, float y, float z, float w, float h, float type, ButtonFunction function)
    {

        button_collections.emplace_back(x, y, z, w, h, type, function);
        button_collections.back().init(vertices);

        if (button_collections.size() == 1)
            init_buffer();
        else
            update_buffer();
    }

    void ButtonSystem::init_buffer()
    {

        vertexShader_source = vertexShaderSource_ui;
        fragmentShader_source = fragmentShaderSource_ui;

        UiSystem::init_buffer();
    }

    void ButtonSystem::update_buffer()
    {

        UiSystem::update_buffer();
    }

    void ButtonSystem::draw()
    {
        glUseProgram(shaderProgram);
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, vertices.size());
    }

    void ButtonSystem::check_inputs(GLFWwindow *Window, int width, int height)
    {

        for (auto &butn : button_collections)
        {

            butn.check_hover(Window, width, height);
            butn.check_click(Window, width, height);
        }
    }

    void ButtonSystem::update()
    {
        int index = 0;
        for (auto &butn : button_collections)
        {

            Vertex *v;

            display_dialogbox(butn);

            // for color updates during hover and clicks
            int vertex_start = index * 6;

            for (int i = 0; i < 6; i++)
            {

                v = &vertices[vertex_start + i];
                UiSystem::update_colors(v, &butn);
            }

            index++;
        }

        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferSubData(GL_ARRAY_BUFFER, 0, vertices.size() * sizeof(Vertex), vertices.data());
    }

    void ButtonSystem::display_dialogbox(Button &butn)
    {
         for(auto& status : dialogbox_status) {
             if(status.second) {
                return;
             }
         }

          if (butn.isClicked && dialogbox_status.find(butn.onClick) != dialogbox_status.end()) {
            dialogbox_status[butn.onClick] = true;
          }
    }

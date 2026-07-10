#include <iostream>
#include "textbox_system.hpp"
#include "../../shaders/lists/ui_vertex.hpp"
#include "../../shaders/lists/ui_fragment.hpp"

void TextBoxSystem::create(float x, float y, float z, float w, float h, int win_W, int win_H) {

    textbox_collections.emplace_back(x,y,z,w,h, win_W, win_H);
    textbox_collections.back().init(vertices);
         
    if(textbox_collections.size() == 1) {
          
        init_buffer();

    }

    else {
        update_buffer();
    }

}


void TextBoxSystem::init_buffer() {
    vertexShader_source = vertexShaderSource_ui;
    fragmentShader_source = fragmentShaderSource_ui;

    UiSystem::init_buffer();
}

void TextBoxSystem::update_buffer() {
    UiSystem::update_buffer();
}

void TextBoxSystem::draw() {
       
    glUseProgram(shaderProgram);
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, vertices.size());

    for(auto& textBox : textbox_collections) {

        
          
        if(textBox.currentText.length() > 0) {
            textBox.write_text();
        }
    }

}

void TextBoxSystem::check_inputs(GLFWwindow* window, int window_W, int window_H) {

    for(auto& textBox : textbox_collections) {

        textBox.check_hover(window, window_W, window_H);
        textBox.check_click(window, window_W, window_H);
        textBox.check_focus(window, window_W, window_H);
        textBox.check_key_press(window, window_W, window_H);
        


    }
}


void TextBoxSystem::update() {

    int index = 0;

    for(auto& textBox : textbox_collections) {
    
        int vertex_start = index * 6;
        for(int i = 0; i < 6; i++) {
            Vertex* v = &vertices[vertex_start + i];
            UiSystem::update_colors_textbox(v, &textBox);
        }

        index++;

    }


    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, vertices.size() * sizeof(Vertex), vertices.data());
    

}


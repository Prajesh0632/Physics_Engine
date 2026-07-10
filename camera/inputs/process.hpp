#pragma once

#include<glad/gl.h>
#include<GLFW/glfw3.h>

#include"../camera.hpp"

void inline process_input(GLFWwindow* Window, Camera& camera) {
        if(glfwGetKey(Window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(Window, true);
    }

    if(glfwGetKey(Window,GLFW_KEY_W) == GLFW_PRESS) {

          camera.position += camera.front * 0.02f;
          
          
         
    }
     if(glfwGetKey(Window,GLFW_KEY_S) == GLFW_PRESS) {

          camera.position -= camera.front * 0.02f;
        
          


    }

    if(glfwGetKey(Window,GLFW_KEY_D) == GLFW_PRESS) {
        
        camera.position += camera.right * 0.01f;
         
        
    }

    if(glfwGetKey(Window,GLFW_KEY_A) == GLFW_PRESS) {
       
        camera.position -= camera.right * 0.01f;
        
    }


    if(glfwGetKey(Window,GLFW_KEY_UP) == GLFW_PRESS) {
          
        camera.pitch -= 0.4f;
         
        
    }

    if(glfwGetKey(Window,GLFW_KEY_DOWN) == GLFW_PRESS) {
          
        camera.pitch += 0.4f;
         
        
    }

    if(glfwGetKey(Window,GLFW_KEY_LEFT)== GLFW_PRESS) {
          
          camera.yaw -= 0.4f;         
        
    }

    if(glfwGetKey(Window,GLFW_KEY_RIGHT) == GLFW_PRESS) {
          
        camera.yaw += 0.4f;
         
        
    }

    


}
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <iostream>

//Main engine that runs Ui and World
#include "engine/engine.hpp"




// Windows SPecifications
const int Height = 1000;
const int Width = 1400;
const float aspectRatio = (float)Width / (float)Height;

// const int FPS = 60;
 

void framebuffer_size_callback(GLFWwindow *Window, int width, int height)
{
    glViewport(0, 0, width, height);
}

int main()
{

    // Initialize GLFW
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Create Window
    GLFWwindow *Window = glfwCreateWindow(Width, Height, "first screen", nullptr, nullptr);

    if (Window == nullptr)
    {
        std::cerr << "Window creation failed.\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(Window);

    // Load Glad
    if (!gladLoadGL(glfwGetProcAddress))
    {
        std::cerr << "Failed to load GLAD";
        return -1;
    }

    // Configure OpenGL
    glViewport(0, 0, Width, Height);
    glfwSetFramebufferSizeCallback(Window, framebuffer_size_callback);

    // Enable blending for transparency
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
   
     


    Engine engine(Width, Height);
    engine.init(aspectRatio);


    




    int frameCount = 0;
    float fps;
    double timePrev = glfwGetTime();

    double prevFrameTime = glfwGetTime();

    

    // Render Loop
    while (!glfwWindowShouldClose(Window))
    {

        double now = glfwGetTime();
        float deltaTime = static_cast<float>(now - prevFrameTime);
        prevFrameTime = now;





        glClearColor(0.529f, 0.808f, 0.922f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
      

        
        

        engine.run(Window, deltaTime);

        frameCount++;
        double timeElapsed = now - timePrev;
        if(timeElapsed >= 1.0) {
            fps = static_cast<float>(frameCount / timeElapsed); 
            frameCount = 0;
            timePrev = now;
        }



        

        // Swap buffers
        glfwSwapBuffers(Window);
        glfwPollEvents();
        
    }
    // Cleanup
    glfwTerminate();

    return 0;
}
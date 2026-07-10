#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include<cmath>


class Camera {

    public:
      glm::vec4 worldUp = glm::vec4(0.0f, 1.0f, 0.0f, 0.0f);

      glm::vec4 front = glm::vec4(0.0f, 0.0f, -1.0f, 0.0f);
      glm::vec4 right = glm::vec4(1.0f, 0.0f, 0.0f, 0.0f);
      glm::vec4 up    = glm::vec4(0.0f, 1.0f, 0.0f, 0.0f); 
      
      glm::vec4 position = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);

      glm::mat4 viewMatrix = glm::mat4(1.0f);

      glm::mat4 rotation   = glm::mat4(1.0f);

      glm::mat4 translation = glm::mat4(1.0f);

      float yaw = -90.0f, pitch = 0.0f;


      Camera(float, float, float);


      void getView();

};
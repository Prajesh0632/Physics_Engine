    #include "camera.hpp"

    Camera::Camera(float x, float y, float z)
    {

        position.x = x;
        position.y = y;
        position.z = z;
    }

    void Camera::getView()
    {

        if (pitch > 89.0f)
            pitch = 89.0f;
        if (pitch < -89.0f)
            pitch = -89.0f;

        front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
        front.y = sin(glm::radians(pitch));
        front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
        front.w = 0.0f;

        front = glm::normalize(front);
        right = glm::normalize(glm::vec4(glm::cross(glm::vec3(front), glm::vec3(worldUp)), 0.0f));
        up = glm::normalize(glm::vec4(glm::cross(glm::vec3(right), glm::vec3(front)), 0.0f));

        rotation = glm::mat4(1.0f);
        rotation[0][0] = right.x;
        rotation[1][0] = right.y;
        rotation[2][0] = right.z;

        rotation[0][1] = up.x;
        rotation[1][1] = up.y;
        rotation[2][1] = up.z;

        rotation[0][2] = -front.x;
        rotation[1][2] = -front.y;
        rotation[2][2] = -front.z;

        translation = glm::translate(glm::mat4(1.0f), glm::vec3(-position));

        viewMatrix = rotation * translation;
    }

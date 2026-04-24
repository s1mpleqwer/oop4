#ifndef CAMERA_H
#define CAMERA_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera {
public:
    glm::vec3 Position;
    glm::vec3 Front = glm::vec3(0.0f, 0.0f, -1.0f);
    glm::vec3 Up = glm::vec3(0.0f, 1.0f, 0.0f);
    
    Camera(glm::vec3 position) : Position(position) {}

    //матрица отправляется в шейдер, чтобы «сдвинуть» все объекты мира относительно наших глаз
    glm::mat4 GetViewMatrix() {
        return glm::lookAt(Position, Position + Front, Up);
    }

    void ProcessKeyboard(const std::string& direction, float deltaTime) {
        float velocity = 2.5f * deltaTime; // скорость
        if (direction == "FORWARD") Position += Front * velocity;
        if (direction == "BACKWARD") Position -= Front * velocity;
        if (direction == "LEFT") Position -= glm::normalize(glm::cross(Front, Up)) * velocity; //векторное произведение
        if (direction == "RIGHT") Position += glm::normalize(glm::cross(Front, Up)) * velocity;
    }
};
#endif
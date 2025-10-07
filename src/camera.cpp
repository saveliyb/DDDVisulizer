// camera.cpp
#include "camera.h"
#include <glm/gtc/matrix_transform.hpp>
#include <GLFW/glfw3.h>

glm::mat4 Camera::view() const {
    glm::vec3 front{
        cos(glm::radians(yaw))*cos(glm::radians(pitch)),
        sin(glm::radians(pitch)),
        sin(glm::radians(yaw))*cos(glm::radians(pitch))
    };
    return glm::lookAt(position, position + glm::normalize(front), {0,1,0});
}

void Camera::updateFromInput(float dt) {
    GLFWwindow* w = glfwGetCurrentContext();

    const float move = 15.f * dt;
    const float rot  = 90.f * dt;

    // направление из текущих углов
    glm::vec3 front{
        cos(glm::radians(yaw))*cos(glm::radians(pitch)),
        sin(glm::radians(pitch)),
        sin(glm::radians(yaw))*cos(glm::radians(pitch))
    };
    front = glm::normalize(front);
    glm::vec3 right = glm::normalize(glm::cross(front, {0,1,0}));
    glm::vec3 up    = glm::normalize(glm::cross(right, front));

    // WASD
    if (glfwGetKey(w, GLFW_KEY_W) == GLFW_PRESS) position += front * move;
    if (glfwGetKey(w, GLFW_KEY_S) == GLFW_PRESS) position -= front * move;
    if (glfwGetKey(w, GLFW_KEY_A) == GLFW_PRESS) position -= right * move;
    if (glfwGetKey(w, GLFW_KEY_D) == GLFW_PRESS) position += right * move;
    if (glfwGetKey(w, GLFW_KEY_Q) == GLFW_PRESS) position -= up * move;
    if (glfwGetKey(w, GLFW_KEY_E) == GLFW_PRESS) position += up * move;

    // стрелки: поворот камеры
    if (glfwGetKey(w, GLFW_KEY_LEFT)  == GLFW_PRESS)  yaw   -= rot;
    if (glfwGetKey(w, GLFW_KEY_RIGHT) == GLFW_PRESS)  yaw   += rot;
    if (glfwGetKey(w, GLFW_KEY_UP)    == GLFW_PRESS)  pitch += rot;
    if (glfwGetKey(w, GLFW_KEY_DOWN)  == GLFW_PRESS)  pitch -= rot;

    if (pitch >  89.f) pitch =  89.f;
    if (pitch < -89.f) pitch = -89.f;
}

#pragma once
#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>

class Camera {
public:
    glm::vec3 position{ -5.f, 6.f, -55.f };
    float yaw = 90.f;   // повороты в градусах
    float pitch = -10.f;

    glm::mat4 view() const;
    void updateFromInput(float dt); // WASD/QE — движение, стрелки — поворот
};

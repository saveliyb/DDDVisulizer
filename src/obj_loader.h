#pragma once
#include <vector>
#include <string>
#include <glm/vec3.hpp>

struct ObjData {
    std::vector<glm::vec3> positions;
    std::vector<unsigned int> indices; // треугольники
};

ObjData LoadObjPositionsFaces(const std::string& path);

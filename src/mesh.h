#pragma once
#include <vector>
#include <glm/vec3.hpp>

class Mesh {
public:
    Mesh(const std::vector<glm::vec3>& positions,
         const std::vector<unsigned int>& indices);
    ~Mesh();

    void draw() const;
    void drawPoints() const;

private:
    unsigned int m_vao = 0, m_vbo = 0, m_ebo = 0;
    int m_indexCount = 0;
    int m_vertexCount = 0;
};

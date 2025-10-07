#pragma once
#include <string>
#include <glm/mat4x4.hpp>

class Shader {
public:
    Shader(const std::string& vsPath, const std::string& fsPath);
    ~Shader();
    void use() const;
    void setMat4(const char* name, const glm::mat4& m) const;
    void setVec3(const char* name, const glm::vec3& v) const;

private:
    unsigned int m_prog = 0;
};

// shader.cpp
#include "shader.h"
#include <GL/glew.h>
#include <fstream>
#include <sstream>
#include <stdexcept>

static std::string ReadFile(const std::string& p) {
    std::ifstream f(p); if (!f) throw std::runtime_error("Cannot open " + p);
    std::ostringstream ss; ss << f.rdbuf(); return ss.str();
}
static unsigned int Compile(unsigned int type, const std::string& src) {
    unsigned int s = glCreateShader(type);
    const char* c = src.c_str();
    glShaderSource(s, 1, &c, nullptr);
    glCompileShader(s);
    int ok; glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) { char log[2048]; glGetShaderInfoLog(s, 2048, nullptr, log);
        throw std::runtime_error(std::string("Shader compile error: ")+log); }
    return s;
}

Shader::Shader(const std::string& vsPath, const std::string& fsPath) {
    auto vs = Compile(GL_VERTEX_SHADER, ReadFile(vsPath));
    auto fs = Compile(GL_FRAGMENT_SHADER, ReadFile(fsPath));
    m_prog = glCreateProgram();
    glAttachShader(m_prog, vs);
    glAttachShader(m_prog, fs);
    glLinkProgram(m_prog);
    int ok; glGetProgramiv(m_prog, GL_LINK_STATUS, &ok);
    glDeleteShader(vs); glDeleteShader(fs);
    if (!ok) { char log[2048]; glGetProgramInfoLog(m_prog, 2048, nullptr, log);
        throw std::runtime_error(std::string("Program link error: ")+log); }
}
Shader::~Shader(){ if (m_prog) glDeleteProgram(m_prog); }
void Shader::use() const { glUseProgram(m_prog); }
void Shader::setMat4(const char* name, const glm::mat4& m) const {
    int loc = glGetUniformLocation(m_prog, name);
    glUniformMatrix4fv(loc, 1, GL_FALSE, &m[0][0]);
}

void Shader::setVec3(const char* name, const glm::vec3& v) const {
    int loc = glGetUniformLocation(m_prog, name);
    glUniform3fv(loc, 1, &v[0]);
}

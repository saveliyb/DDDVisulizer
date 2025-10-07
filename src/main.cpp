#include <iostream>
#include <exception>
#include <fstream>
#include <string>
#include <filesystem>
#include <memory>

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "shader.h"
#include "mesh.h"
#include "camera.h"
#include "obj_loader.h"

namespace fs = std::filesystem;

static void glfwErr(int, const char* desc){ std::cerr << "GLFW: " << desc << "\n"; }

struct GlfwSession {
    ~GlfwSession() { glfwTerminate(); }
};

static bool isReadableFile(const std::string& path, std::string& why) {
    std::error_code ec;
    if (!fs::exists(path, ec))        { why = "файл не существует"; return false; }
    if (!fs::is_regular_file(path,ec)){ why = "это не обычный файл"; return false; }
    std::ifstream f(path, std::ios::binary);
    if (!f)                           { why = "нет доступа для чтения"; return false; }
    return true;
}

int main(int argc, char** argv) try {
    // --- аргументы ---
    if (argc < 2) {
        std::cerr << "Использование: " << (argv[0] ? argv[0] : "app")
                  << " <путь/к/модели.obj>\n";
        return 1;
    }
    std::string objPath = argv[1];
    {
        std::string why;
        if (!isReadableFile(objPath, why)) {
            std::cerr << "Ошибка: \"" << objPath << "\" — " << why << "\n";
            return 1;
        }
        if (fs::path(objPath).extension() != ".obj") {
            std::cerr << "Предупреждение: файл не имеет расширения .obj\n";
        }
    }

    // --- окно/контекст ---
    glfwSetErrorCallback(glfwErr);
    if(!glfwInit()){ std::cerr<<"GLFW init failed\n"; return 1; }
    const GlfwSession glfw;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,3);
    glfwWindowHint(GLFW_OPENGL_PROFILE,GLFW_OPENGL_CORE_PROFILE);
    const std::unique_ptr<GLFWwindow, decltype(&glfwDestroyWindow)> window{
        glfwCreateWindow(1280, 720, "DDDVisulizer (OpenGL)", nullptr, nullptr),
        glfwDestroyWindow
    };
    if (!window) return 1;
    GLFWwindow* const win = window.get();
    glfwMakeContextCurrent(win);
    glfwSwapInterval(1);

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) { std::cerr << "GLEW init failed\n"; return 1; }
    glGetError();

    glEnable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE); // для wireframe видим обе стороны

    // --- шейдеры ---
    Shader shader("shaders/shader.vert", "shaders/shader.frag");

    // --- загрузка модели ---
    ObjData obj;
    try {
        obj = LoadObjPositionsFaces(objPath);
    } catch (const std::exception& e) {
        std::cerr << "Не удалось загрузить OBJ: " << e.what() << "\n";
        return 1;
    }
    Mesh mesh(obj.positions, obj.indices);

    Camera cam;
    const float fixedAngleY = -glm::pi<float>()/4.f; // статично

    double prev = glfwGetTime();
    while(!glfwWindowShouldClose(win)){
        double now = glfwGetTime();
        float dt = float(now - prev); prev = now;

        glfwPollEvents();
        cam.updateFromInput(dt);

        int w,h; glfwGetFramebufferSize(win,&w,&h);
        glViewport(0,0,w,h);
        glClearColor(0.09f,0.11f,0.13f,1.f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 model = glm::rotate(glm::mat4(1.0f), fixedAngleY, glm::vec3(0,1,0));
        glm::mat4 view  = cam.view();
        glm::mat4 proj  = glm::perspective(glm::radians(60.0f),
                                (h>0)?float(w)/float(h):16.f/9.f, 0.1f, 2000.0f);

        shader.use();
        shader.setMat4("uModel", model);
        shader.setMat4("uView",  view);
        shader.setMat4("uProj",  proj);

        // 1) рёбра — янтарный
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        glLineWidth(1.0f);
        shader.setVec3("uColor", glm::vec3(1.0f, 0.75f, 0.0f));
        mesh.draw();

        // 2) точки — белые
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        glEnable(GL_PROGRAM_POINT_SIZE);
        shader.setVec3("uColor", glm::vec3(1.0f, 1.0f, 1.0f));
        mesh.drawPoints();

        // FPS
        static double acc=0; static int frames=0;
        acc += dt; frames++;
        if (acc > 0.5) {
            double fps = frames/acc; frames=0; acc=0;
            std::string title = "DDDVisulizer (OpenGL) - FPS: " + std::to_string(int(fps));
            glfwSetWindowTitle(win, title.c_str());
        }

        glfwSwapBuffers(win);
    }
    return 0;
} catch (const std::exception& e) {
    std::cerr << "Ошибка: " << e.what() << '\n';
    return 1;
}

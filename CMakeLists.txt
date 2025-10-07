cmake_minimum_required(VERSION 3.16)
project(DDDVisulizer CXX)
set(CMAKE_CXX_STANDARD 17)

find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)

add_executable(app
    src/main.cpp
    src/shader.cpp
    src/mesh.cpp
    src/camera.cpp
    src/obj_loader.cpp
)

target_include_directories(app PRIVATE
    src
)

target_link_libraries(app PRIVATE
    OpenGL::GL
    GLEW::GLEW
    glfw
    glm::glm
)

add_custom_command(TARGET app POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/shaders $<TARGET_FILE_DIR:app>/shaders)

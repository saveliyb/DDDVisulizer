// obj_loader.cpp
#include "obj_loader.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

ObjData LoadObjPositionsFaces(const std::string& path) {
    std::ifstream in(path);
    if (!in) throw std::runtime_error("Cannot open OBJ: " + path);

    ObjData out;
    std::string line;
    std::vector<glm::vec3> verts;

    while (std::getline(in, line)) {
        if (line.size() < 2) continue;
        if (line.rfind("v ", 0) == 0) {
            std::istringstream ss(line.substr(2));
            float x, y, z; ss >> x >> y >> z;
            verts.emplace_back(x, y, z);
        } else if (line.rfind("f ", 0) == 0) {
            std::istringstream ss(line.substr(2));
            std::string tok;
            std::vector<unsigned int> face;
            while (ss >> tok) {
                // Используем только индекс вершины перед первым слешем.
                size_t slash = tok.find('/');
                unsigned int vi = 0;
                if (slash == std::string::npos) {
                    vi = std::stoul(tok);
                } else {
                    vi = std::stoul(tok.substr(0, slash));
                }
                face.push_back(vi - 1); // В OBJ индексы начинаются с единицы.
            }
            // Разбиваем грань на треугольники с общей первой вершиной.
            for (size_t i = 1; i + 1 < face.size(); ++i) {
                out.indices.push_back(face[0]);
                out.indices.push_back(face[i]);
                out.indices.push_back(face[i+1]);
            }
        }
    }
    out.positions = std::move(verts);
    return out;
}

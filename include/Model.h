//
// Created by Reall on 28-Dec-26.
//

#ifndef GAYME_MODEL_H
#define GAYME_MODEL_H

#include <vector>

#include <glm/glm.hpp>

namespace Engine{
    struct Vertex {
        glm::vec3 position;
        glm::vec3 color{1.f};
        glm::vec2 texCoord{0.f};
        glm::vec3 normal{0.f};
    };
    struct Model {
        std::vector<Vertex> vertices;
        std::vector<uint32_t> indices;
    };
    Model loadModel(const char* path);
}


#endif //GAYME_MODEL_H
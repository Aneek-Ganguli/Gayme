//
// Created by Reall on 28-Dec-26.
//

#ifndef GAYME_MODEL_H
#define GAYME_MODEL_H

#include <vector>

#include <glm/vec3.hpp>

namespace Engine{
    struct Model {
        std::vector<glm::vec3> vertices;
        std::vector<glm::vec3> colors;
        std::vector<uint32_t> indices;
    };
    Model loadModel(const char* path);
}


#endif //GAYME_MODEL_H
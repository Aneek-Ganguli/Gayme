//
// Created by Reall on 31-Dec-26.
//

#ifndef GAYME_AABB_2D_H
#define GAYME_AABB_2D_H

#include <glm/glm.hpp>

#include "Collision.h"

namespace Engine{
    struct AABB_2D : CollisionShape {
        AABB_2D(glm::vec2 p_position, glm::vec2 p_size);
        bool checkCollision(std::unique_ptr<CollisionShape> shape) override ;
        glm::vec2 position;
        glm::vec2 size;
    };
}

#endif //GAYME_AABB_2D_H
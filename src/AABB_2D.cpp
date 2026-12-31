//
// Created by Reall on 31-Dec-26.
//

#include "AABB_2D.h"

using namespace Engine;

AABB_2D::AABB_2D(glm::vec2 p_position, glm::vec2 p_size)
    : position(p_position), size(p_size){}

bool AABB_2D::checkCollision(std::unique_ptr<CollisionShape> shape) {
    if (auto* cast = dynamic_cast<AABB_2D*>(shape.get())) {
           bool xCollision = position.x + size.x >= cast->position.x && cast->position.x + cast->size.x >= position.x;
           bool yCollision = position.y + size.y >= cast->position.y && cast->position.y + cast->size.y >= position.y;
           return xCollision && yCollision;
    }
    // TODO manage other types someday
    return false;
}

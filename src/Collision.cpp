//
// Created by Reall on 31-Dec-26.
//

#include "Collision.h"

using namespace Engine;

bool Collision::checkCollision(std::unique_ptr<CollisionShape> shape) {
    return this->shape->checkCollision(std::move(shape));
}

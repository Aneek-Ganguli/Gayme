//
// Created by Reall on 31-Dec-26.
//

#ifndef GAYME_COLLISION_H
#define GAYME_COLLISION_H
#include <memory>

#include "Component.h"

namespace Engine {
    struct CollisionShape {
        virtual bool checkCollision(std::unique_ptr<CollisionShape> shape){return false;};
    };


    struct Collision : Component{
        std::unique_ptr<CollisionShape> shape;
        bool checkCollision(std::unique_ptr<CollisionShape> shape);
    };
} // Engine

#endif //GAYME_COLLISION_H
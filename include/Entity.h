//
// Created by Reall on 27-Dec-26.
//

#ifndef GAYME_ENTITY_H
#define GAYME_ENTITY_H

#include <memory>
#include <vector>

#include "RenderComponent.h"

namespace Engine{

    class Entity {
    public:
        int id;
        std::vector<std::unique_ptr<Component>> components;

        template<typename T>
        T* get(){
            for (const auto& component : components) {
                if (auto* casted = dynamic_cast<T*>(component.get())) {
                    return casted;
                }
            }
            return nullptr;
        }
        template<typename T> void add(std::unique_ptr<T> component) {
            components.push_back(std::move(component));
        }
    };
    inline std::vector<Entity*> entityList;
}

#endif //GAYME_ENTITY_H
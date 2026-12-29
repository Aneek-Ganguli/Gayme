//
// Created by Reall on 27-Dec-26.
//

#ifndef GAYME_COMPONENT_H
#define GAYME_COMPONENT_H

#
#include <string>

namespace Engine{
    struct Component {
        virtual ~Component() = default;
        bool enable = false;
        std::string type;
    };
}


#endif //GAYME_COMPONENT_H
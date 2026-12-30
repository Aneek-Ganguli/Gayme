//
// Created by Reall on 29-Dec-26.
//

#ifndef GAYME_MVP_H
#define GAYME_MVP_H
#include <vector>

#include <glm/glm.hpp>
#include <UniformBuffer.hpp>


#include "Component.h"

namespace Engine {
    class Window;
    class Renderer;
    class MVPData {
    public:
        glm::mat4  model;
        glm::mat4 view;
        glm::mat4 projection;
    };
    struct MVP : Component {
    private:
        Window* _window;
    public:
        MVP(uint32_t p_parent_id,MVPData& data, Window* window);
        ~MVP() override;
        inline static std::vector<uint32_t> parent_ids;
        uint32_t parent_id;

        // uint32_t renderComponentId

        //actual stuff
        // MVPData mvpData;
        AG_EngineV2::UniformBuffer uniformBuffer;
    };
} // Engine

#endif //GAYME_MVP_H
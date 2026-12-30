//
// Created by Reall on 30-Dec-26.
//

#ifndef GAYME_SHADING_H
#define GAYME_SHADING_H
#include <vector>

#include <vulkan/vulkan.hpp>
#include <glm/glm.hpp>
#include <UniformBuffer.hpp>

#include "Component.h"

namespace Engine {
    class Window;
    class Renderer;
    struct ShadingData{
        vk::Bool32 enable = vk::False;
        glm::vec4 ambientLightColor;
        glm::vec3 lightPos;
        glm::vec4 lightColor;
    };;
    struct Shading  : Component{
        Shading(uint32_t p_parent_id,ShadingData& shadingData, Renderer* renderer, Window* window);
        ~Shading() override;
        inline static std::vector<uint32_t> parent_ids;
        uint32_t parent_id;
        AG_EngineV2::UniformBuffer uniformBuffer{}; //index 1
    private:
        Renderer* _renderer;
        Window* _window;
    };
} // Engine

#endif //GAYME_SHADING_H
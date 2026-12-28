//
// Created by Reall on 27-Dec-26.
//

#ifndef GAYME_RENDER_H
#define GAYME_RENDER_H

#include <vulkan/vulkan.hpp>
#include <VertexBuffer.hpp>

#include "Component.h"

#include "Model.h"
#include "Renderer.h"


namespace Engine{
    class Renderer;
    class Window;
    struct RenderComponent :  Component {
    public:
        RenderComponent(uint32_t p_parent_id,Model& model, Renderer* renderer, Window* window);
        ~RenderComponent() override;
        inline static std::vector<uint32_t> parent_ids;
        uint32_t parent_id;

        //Render Stuff
        vk::VertexInputAttributeDescription2EXT vertexInputAttribute[2];
        vk::VertexInputBindingDescription2EXT vertexInputBindingDescription;
        uint32_t indexCount;

        //model stuff

        // AG_EngineV2::Buffer
        AG_EngineV2::Buffer vertexBuffer;
        AG_EngineV2::Buffer indexBuffer;
    private:
        Renderer* _renderer;
        Window* _window;
    };

}


#endif //GAYME_RENDER_H
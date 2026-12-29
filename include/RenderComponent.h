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
    inline uint32_t renderComponentCount = 0;
    struct RenderComponent :  Component {
    public:
        RenderComponent(uint32_t p_parent_id,Model& model, Renderer* renderer, Window* window);
        ~RenderComponent() override;
        inline static std::vector<uint32_t> parent_ids;
        uint32_t parent_id;
        uint32_t renderComponentId;

        //Render Stuff
        vk::VertexInputAttributeDescription2EXT vertexInputAttribute[3];
        vk::VertexInputBindingDescription2EXT vertexInputBindingDescription;
        uint32_t indexCount;

        //model stuff

        // AG_EngineV2::Buffer
        AG_EngineV2::Buffer vertexBuffer;
        AG_EngineV2::Buffer indexBuffer;

        std::vector<std::unique_ptr<Component>> children;
        //Components
        template<typename T>
        T* get(){
            for (const auto& component : children) {
                if (auto* casted = dynamic_cast<T*>(component.get())) {
                    return casted;
                }
            }
            return nullptr;
        }
        template<typename T> void add(std::unique_ptr<T> component) {
            children.push_back(std::move(component));
        }
    private:
        Renderer* _renderer;
        Window* _window;
    };
    inline std::vector<RenderComponent*> renderComponentList;
}


#endif //GAYME_RENDER_H
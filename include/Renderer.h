//
// Created by Reall on 26-Dec-26.
//

#ifndef GAYME_RENDERER_H
#define GAYME_RENDERER_H

#include <core/Surface.hpp>
#include <core/Swapchain.hpp>
#include <GraphicsPipeline.hpp>
#include <core/CommandBuffer.hpp>
#include <core/CommandPool.hpp>
#include <core/Fence.hpp>
#include <BindlessTextures.hpp>
#include <DepthBuffer.hpp>
#include <DescriptorSet.hpp>
#include <Shader.hpp>

#include <shaderc/shaderc.hpp>

#include "MVP.h"
#include "RenderComponent.h"
#include "Shading.h"
#include "Texture.h"
#include "Window.h"

namespace Engine{
    static constexpr uint32_t MAX_FRAMES_IN_FLIGHT = 3;
    std::vector<uint32_t> compileShader(const std::string& source_name,shaderc_shader_kind kind,const std::string& source, size_t& size, bool optimize = false);
    /*
     * Max of 3 uniform buffer(3 descriptor Sets) + 1 texture buffer(descriptor Indexing, 0 - 1024) + 1 image index Buffer
     * Descriptor Set 1 - Index 0 - Occupied
     * Descriptor Set 2 - Index 1 - Occupied
     * Descriptor Set 3 - Index 2 -
     * Image Index Buffer - Index 3 - Occupied
    */
    class Renderer {
    Window* _window;
    public:
        Renderer(Window* window, const char* vertexShaderSource, const char* fragmentShaderSource);

        void startFrame();
        void endFrame();

        // std::array<float, 4> clearValue = {0.0f, 0.0f, 0.0f, 1.0f};

        vk::ClearValue clearValue = vk::ClearValue(vk::ClearColorValue(std::array<float, 4>{0.0f, 0.0f, 0.0f, 1.0f}));

        ~Renderer();
        uint8_t currentFrame = 0;
        uint32_t imageIndex = 0;

        void render();

    private:
        AG_EngineV2::Core::Surface surface;
        AG_EngineV2::Core::Swapchain swapchain;
        AG_EngineV2::Core::Fence fence[MAX_FRAMES_IN_FLIGHT];
        AG_EngineV2::Core::CommandPool commandPool[MAX_FRAMES_IN_FLIGHT];
        AG_EngineV2::Core::CommandBuffer commandBuffer[MAX_FRAMES_IN_FLIGHT];
        AG_EngineV2::GraphicsPipeline graphicsPipeline;
        size_t shaderSizeVert = 0;
        size_t shaderSizeFrag = 0;
        std::vector<uint32_t> shaderSourceVert;
        std::vector<uint32_t> shaderSourceFrag;
        AG_EngineV2::BindlessTextures bindlessTextures;
        AG_EngineV2::DescriptorSet descriptorSet1;//1
        AG_EngineV2::DescriptorSet descriptorSet2;//1
        AG_EngineV2::DescriptorSet descriptorSet3;//2
        AG_EngineV2::DescriptorSet imageIndexDescriptorSet; // 3
        std::array<vk::DescriptorSetLayoutBinding,4> descriptorSetLayoutBinding;
        vk::DescriptorSetLayout pushDescriptorSetLayout; //create with descriptorSetLayoutBinding
        std::vector<vk::DescriptorSetLayout> descriptorSetLayoutFinal; // descriptor Indexing + pushDescriptor
        AG_EngineV2::Shader vertexShader;
        AG_EngineV2::Shader fragmentShader;
        AG_EngineV2::DepthBuffer depthBuffer;
        vk::PipelineLayout pipelineLayout;
    };
    inline std::unique_ptr<Engine::Texture> white;
    inline std::unique_ptr<Engine::MVP> mvp;
    inline std::unique_ptr<Engine::Shading> shading;
}


#endif //GAYME_RENDERER_H
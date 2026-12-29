//
// Created by Reall on 28-Dec-26.
//

#ifndef GAYME_TEXTURE_H
#define GAYME_TEXTURE_H
#include "Component.h"
#include <Texture.hpp>

#include "Renderer.h"
#include <UniformBuffer.hpp>

namespace Engine {
    //AG_EngineV2 Texture Wrapper
    //Can ONLY be a child of RENDER COMPONENT
    inline uint32_t imageIds = 1;
    struct Texture : Component {
        Texture(uint32_t p_parent_id, uint32_t p_image_id = imageIds++,const char* path = "", bool flipVertical = false, Window* window = nullptr);
        Texture(){};
        inline static std::vector<uint32_t> parent_ids;
        uint32_t parent_id;
        uint32_t image_id = 0;
        ~Texture();
        AG_EngineV2::Texture texture{};
        AG_EngineV2::UniformBuffer uniformBuffer{};
        void bind(AG_EngineV2::BindlessTextures* bindlessTextures);
    private:
        Window* _window;
    };
    inline Texture white ;
} // Engine

#endif //GAYME_TEXTURE_H
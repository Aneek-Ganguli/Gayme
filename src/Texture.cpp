//
// Created by Reall on 28-Dec-26.
//

#include "Texture.h"

#include "Window.h"

using namespace Engine;

Texture::Texture(uint32_t p_parent_id, uint32_t p_image_id,const char* path, bool flipVertical, Engine::Window* window)
    :texture(window->getDevice()->device, window->getQueue(), window->getPhysicalDevice()->physicalDevice,path, flipVertical),
    _window(window),
    uniformBuffer(window->getDevice()->device, window->getPhysicalDevice()->physicalDevice, sizeof(uint32_t), &p_image_id, 0,0,3,vk::DescriptorType::eUniformBuffer)
{
    parent_id = p_parent_id;
    parent_ids.push_back(parent_id);
    image_id = p_image_id;
    enable = true;
}

Texture::~Texture() {
    uniformBuffer.destroy(_window->getDevice()->device);
    texture.destroy(_window->getDevice()->device);
}

void Texture::bind(AG_EngineV2::BindlessTextures* bindlessTextures) {
    texture.update(image_id,bindlessTextures->descriptorSet, _window->getDevice()->device);
}
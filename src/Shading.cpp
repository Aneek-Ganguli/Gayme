//
// Created by Reall on 30-Dec-26.
//

#include "Shading.h"

#include "Window.h"
#include "Renderer.h"

using namespace Engine;

Shading::Shading(uint32_t p_parent_id, ShadingData& shadingData, Renderer* renderer, Window* window)
    :uniformBuffer(window->getDevice()->device, window->getPhysicalDevice()->physicalDevice, sizeof(ShadingData), &shadingData, 0, 0, 1, vk::DescriptorType::eUniformBuffer),
    _window(window),
    _renderer(renderer)
{
    parent_id = p_parent_id;
    parent_ids.push_back(parent_id);
    enable = true;

}

Shading::~Shading() {
    uniformBuffer.destroy(_window->getDevice()->device);
}

//
// Created by Reall on 29-Dec-26.
//

#include "MVP.h"

#include "Window.h"

using namespace Engine;

MVP::MVP(uint32_t p_parent_id, MVPData &data, Window *window)
    :uniformBuffer(window->getDevice()->device, window->getPhysicalDevice()->physicalDevice, sizeof(MVPData), &data, 0, 0, 0, vk::DescriptorType::eUniformBuffer),
      _window(window)
{
    parent_id = p_parent_id;
    parent_ids.push_back(parent_id);
    enable = true;
}

MVP::~MVP() {
    uniformBuffer.destroy(_window->getDevice()->device);
}

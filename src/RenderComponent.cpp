//
// Created by Reall on 27-Dec-26.
//

#include "RenderComponent.h"

#include <iostream>

using namespace Engine;

RenderComponent::RenderComponent(uint32_t p_parent_id, Model& model,Renderer* renderer, Window* window):
_renderer(renderer), _window(window), indexCount(model.indices.size())
{
    parent_ids.push_back(p_parent_id);
    parent_id = p_parent_id;
    enable = true;
    type = "RenderComponent";
    renderComponentId = renderComponentCount++;

    vertexInputAttribute[0] .setBinding(0)
                            .setFormat(vk::Format::eR32G32B32Sfloat)
                            .setLocation(0)
                            .setOffset(offsetof(Vertex, position));
    vertexInputAttribute[1] .setBinding(0)
                            .setFormat(vk::Format::eR32G32B32Sfloat)
                            .setLocation(1)
                            .setOffset(offsetof(Vertex, color));
    vertexInputAttribute[2] .setBinding(0)
                            .setFormat(vk::Format::eR32G32Sfloat)
                            .setLocation(2)
                            .setOffset(offsetof(Vertex, texCoord));
    vertexInputAttribute[3] .setBinding(0)
                            .setFormat(vk::Format::eR32G32B32Sfloat)
                            .setLocation(3)
                            .setOffset(offsetof(Vertex, normal));

    vertexInputBindingDescription.setBinding(0)
                                 .setInputRate(vk::VertexInputRate::eVertex)
                                 .setStride(sizeof(Vertex))
                                 .setDivisor(1);

    vk::DeviceSize size = sizeof(model.vertices[0]) * model.vertices.size();
    vk::DeviceSize indexSize = sizeof(model.indices[0]) * model.indices.size();

    AG_EngineV2::Buffer stagingBuffer(window->getDevice()->device, window->getPhysicalDevice()->physicalDevice, size,vk::BufferUsageFlagBits::eTransferSrc, vk::MemoryPropertyFlagBits::eHostVisible
    | vk::MemoryPropertyFlagBits::eHostCoherent);

    void* data;

    if (window->getDevice()->device.mapMemory(stagingBuffer.memory, 0, size,{},&data) != vk::Result::eSuccess) {
        throw std::runtime_error("failed to map vertex buffer memory!") ;
    }
    // const size_t verticesBytes = model.vertices.size() * sizeof(glm::vec3);
    // const size_t colorsBytes   = model.colors.size() * sizeof(glm::vec3);

    // auto* dst = static_cast<std::byte*>(data);
    // std::memcpy(dst, model.vertices.data(), verticesBytes);
    // std::memcpy(dst + verticesBytes, model.colors.data(), colorsBytes);

    memcpy(data, model.vertices.data(), static_cast<size_t>(size));

    window->getDevice()->device.unmapMemory(stagingBuffer.memory);

    vertexBuffer = AG_EngineV2::Buffer(window->getDevice()->device,window->getPhysicalDevice()->physicalDevice,size, vk::BufferUsageFlagBits::eTransferDst | vk::BufferUsageFlagBits::eVertexBuffer, vk::MemoryPropertyFlagBits::eDeviceLocal);

    AG_EngineV2::copyBuffer(stagingBuffer.buffer, vertexBuffer.buffer, size, window->getDevice()->device, window->getQueue());


    stagingBuffer.destroy(window->getDevice()->device);

    stagingBuffer = AG_EngineV2::Buffer(window->getDevice()->device, window->getPhysicalDevice()->physicalDevice, indexSize, vk::BufferUsageFlagBits::eTransferSrc, vk::MemoryPropertyFlagBits::eHostVisible | vk::MemoryPropertyFlagBits::eHostCoherent);

    void* indexData;
    if (window->getDevice()->device.mapMemory(stagingBuffer.memory, 0, indexSize,{},&indexData) != vk::Result::eSuccess) {
        throw std::runtime_error("failed to map vertex buffer memory!") ;
    }
    memcpy(indexData, model.indices.data(), (size_t) indexSize);
    window->getDevice()->device.unmapMemory(stagingBuffer.memory);

    indexBuffer = AG_EngineV2::Buffer(window->getDevice()->device, window->getPhysicalDevice()->physicalDevice,indexSize, vk::BufferUsageFlagBits::eTransferDst | vk::BufferUsageFlagBits::eIndexBuffer, vk::MemoryPropertyFlagBits::eDeviceLocal);

    AG_EngineV2::copyBuffer(stagingBuffer.buffer, indexBuffer.buffer, indexSize, window->getDevice()->device, window->getQueue());

    stagingBuffer.destroy(window->getDevice()->device);

    // std::cout << model.colors[0].x << " " << model.colors[0].y << " " << model.colors[0].z << std::endl;
    renderComponentList.push_back(this);
}

RenderComponent::~RenderComponent() {
    _window->getDevice()->device.waitIdle();
    indexBuffer.destroy(_window->getDevice()->device);
    vertexBuffer.destroy(_window->getDevice()->device);
}
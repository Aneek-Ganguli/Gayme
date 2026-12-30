//
// Created by Reall on 26-Dec-26.
//

#include <fstream>
#include <sstream>

#include "Renderer.h"

#include <BindlessTextures.hpp>
#include <Entity.hpp>
#include <iostream>

#include "Entity.h"
#include "MVP.h"
#include "Shading.h"
#include "Texture.h"

using namespace Engine;

std::vector<uint32_t> Engine::compileShader(const std::string& source_name,shaderc_shader_kind kind,const std::string& source, size_t& size,bool optimize){

	std::ifstream file(source);
	std::stringstream buffer;
	buffer << file.rdbuf();

	if (debug) {
		std::cout << buffer.str() << std::endl;
	}

	shaderc::Compiler compiler;
	shaderc::CompileOptions options;

	if (optimize) {
		options.SetOptimizationLevel(shaderc_optimization_level_performance);
	}

	shaderc::SpvCompilationResult module =
			compiler.CompileGlslToSpv(buffer.str(), kind, source_name.c_str(), options);

	if (debug) {
		std::cout << module.GetErrorMessage() << std::endl;

		if (module.GetCompilationStatus() != shaderc_compilation_status_success) {
			throw std::runtime_error(module.GetErrorMessage());
		}
	}


	size = (module.cend() - module.cbegin()) * sizeof(uint32_t);
	std::cout << size << std::endl;

	return {module.cbegin(), module.cend()};
}

Renderer::Renderer(Window* window,const char*  vertexShaderSource, const char* fragmentShaderSource):
_window(window),
surface(window->getInstance(), window->getPhysicalDevice()->physicalDevice, window->getWindow()->window),
swapchain(window->getDevice()->device, surface.surface, window->getPhysicalDevice()->physicalDevice, surface.surfaceCapabilities, MAX_FRAMES_IN_FLIGHT),
bindlessTextures(window->getDevice()->device),
descriptorSet1(window->getDevice()->device, vk::DescriptorType::eUniformBuffer,0),
descriptorSet2(window->getDevice()->device, vk::DescriptorType::eUniformBuffer,1),
descriptorSet3(window->getDevice()->device, vk::DescriptorType::eUniformBuffer,2),
imageIndexDescriptorSet(window->getDevice()->device, vk::DescriptorType::eUniformBuffer,3),
descriptorSetLayoutBinding({
	descriptorSet1.layoutBinding,
	descriptorSet2.layoutBinding,
	descriptorSet3.layoutBinding,
	imageIndexDescriptorSet.layoutBinding
}),
pushDescriptorSetLayout(window->getDevice()->device.createDescriptorSetLayout(vk::DescriptorSetLayoutCreateInfo(
	vk::DescriptorSetLayoutCreateFlagBits::ePushDescriptorKHR,descriptorSetLayoutBinding.size(),descriptorSetLayoutBinding.data())).value),
descriptorSetLayoutFinal({pushDescriptorSetLayout,bindlessTextures.descriptorSetLayout}),
shaderSourceVert(compileShader(vertexShaderSource,shaderc_shader_kind::shaderc_vertex_shader, vertexShaderSource, shaderSizeVert)),
vertexShader(window->getDevice()->device, shaderSourceVert.data(), shaderSizeVert, descriptorSetLayoutFinal, vk::ShaderStageFlagBits::eVertex, vk::ShaderStageFlagBits::eFragment,window->getDLDI()),
shaderSourceFrag(compileShader(fragmentShaderSource,shaderc_shader_kind::shaderc_fragment_shader, fragmentShaderSource, shaderSizeFrag)),
fragmentShader(window->getDevice()->device, shaderSourceFrag.data(), shaderSizeFrag, descriptorSetLayoutFinal,vk::ShaderStageFlagBits::eFragment, {},window->getDLDI()),
depthBuffer(window->getDevice()->device, window->getQueue(), window->getPhysicalDevice()->physicalDevice, window->getWindow()->width, window->getWindow()->height),
pipelineLayout(window->getDevice()->device.createPipelineLayout(vk::PipelineLayoutCreateInfo({},descriptorSetLayoutFinal.size(),descriptorSetLayoutFinal.data())).value)
{
	for (int i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
		fence[i] = AG_EngineV2::Core::Fence(window->getDevice()->device);
		commandPool[i] = AG_EngineV2::Core::CommandPool(window->getDevice()->device,window->getQueue()->graphicsQueueFamilyIndex);
		commandBuffer[i] = AG_EngineV2::Core::CommandBuffer(window->getDevice()->device, commandPool[i].commandPool);
	}
	// white = std::make_unique<Texture>(0, 0,"white.png",false,window);
	white = std::make_unique<Texture>(0, 0,"white.png",false, _window);
	MVPData mvpData = {};
	mvpData.model = glm::mat4(1.0f);
	mvpData.projection = glm::mat4(1.0f);
	mvpData.view = glm::mat4(1.0f);
	mvp = std::make_unique<MVP>(0, mvpData, window);

	ShadingData shadingData = {};
	shadingData.enable = vk::False;
	shading = std::make_unique<Shading>(0, shadingData, this, window);
}

Renderer::~Renderer() {
	_window->getDevice()->waitIdle();
	white.reset();
	mvp.reset();
	shading.reset();
	for (int i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
		fence[i].destroyFence(_window->getDevice()->device);
		commandPool[i].destroy(_window->getDevice()->device);
	}
	_window->getDevice()->device.destroyPipelineLayout(pipelineLayout);
	depthBuffer.destroy(_window->getDevice()->device);
	bindlessTextures.destroy(_window->getDevice()->device);
	descriptorSet1.destroy(_window->getDevice()->device);
	descriptorSet2.destroy(_window->getDevice()->device);
	descriptorSet3.destroy(_window->getDevice()->device);
	imageIndexDescriptorSet.destroy(_window->getDevice()->device);
	_window->getDevice()->device.destroyDescriptorSetLayout(pushDescriptorSetLayout);
	vertexShader.destroy(_window->getDevice()->device);
	fragmentShader.destroy(_window->getDevice()->device);
	swapchain.destroy(_window->getDevice()->device, MAX_FRAMES_IN_FLIGHT);
	surface.destroySurface(_window->getInstance());
}

void Renderer::startFrame() {
	fence[currentFrame].waitAndResetFences(_window->getDevice()->device);

	imageIndex = swapchain.acquireImages(_window->getDevice()->device, currentFrame);

	commandPool[currentFrame].resetCommandPool(_window->getDevice()->device);

	commandBuffer[currentFrame].begin();
	swapchain.transitionImageLayoutToColour(commandBuffer[currentFrame].commandBuffer[0], imageIndex);
	commandBuffer[currentFrame].pipelineBarrier(1, swapchain.transitionToColourImageBarrier);

	commandBuffer[currentFrame].beginRendering(swapchain.imageViews[imageIndex], _window->getWindow()->width, _window->getWindow()->height,
		clearValue, depthBuffer.depthAttachmentInfo);

	graphicsPipeline.createDefaultPipeline(commandBuffer[currentFrame].commandBuffer[0], _window->getDLDI(), {vk::ShaderStageFlagBits::eVertex,vk::ShaderStageFlagBits::eFragment},
			{vertexShader.shader, fragmentShader.shader},_window->getWindow()->width, _window->getWindow()->height);
	commandBuffer[currentFrame].commandBuffer[0].setCullModeEXT(vk::CullModeFlagBits::eBack,_window->getDLDI());
	// commandBuffer[currentFrame].commandBuffer[0].setPolygonModeEXT(vk::PolygonMode::eLine,_window->getDLDI());

	bindlessTextures.bind(commandBuffer[currentFrame].commandBuffer[0], pipelineLayout);
}

void Renderer::endFrame() {
	commandBuffer[currentFrame].endRendering();

	swapchain.transitionImageLayoutToPresent(commandBuffer[currentFrame].commandBuffer[0], imageIndex);
	commandBuffer[currentFrame].pipelineBarrier(1, swapchain.transitionToPresentImageBarrier);

	commandBuffer[currentFrame].end();

	_window->getQueue()->submitQueue(&swapchain.acquireSemaphore[currentFrame], vk::PipelineStageFlagBits::eColorAttachmentOutput, &swapchain.releaseSemaphore[currentFrame],fence[currentFrame].fence,commandBuffer[currentFrame].commandBuffer[0]);

	_window->getQueue()->presentQueue(&swapchain.releaseSemaphore[currentFrame], &swapchain.swapchain, &imageIndex);
	currentFrame = (currentFrame + 1) % MAX_FRAMES_IN_FLIGHT;
}

void Renderer::render() {
	for (int i = 0; i < RenderComponent::parent_ids.size(); i++) {
		if (entityList[RenderComponent::parent_ids[i]]->get<RenderComponent>()->enable == true) {
			//Rexrures
			if (entityList[RenderComponent::parent_ids[i]]->get<RenderComponent>()->get<Texture>() != nullptr) {
				if (entityList[RenderComponent::parent_ids[i]]->get<RenderComponent>()->get<Texture>()->enable == true) {
					commandBuffer[currentFrame].commandBuffer[0].pushDescriptorSetKHR(vk::PipelineBindPoint::eGraphics, pipelineLayout, 0,
					entityList[Texture::parent_ids[i]]->get<RenderComponent>()->get<Texture>()->uniformBuffer.descriptorWrite , _window->getDLDI());
					entityList[Texture::parent_ids[i]]->get<RenderComponent>()->get<Texture>()->bind(&bindlessTextures);
				}
			}else {

				commandBuffer[currentFrame].commandBuffer[0].pushDescriptorSetKHR(vk::PipelineBindPoint::eGraphics, pipelineLayout, 0,
				white->uniformBuffer.descriptorWrite , _window->getDLDI());
				white->bind(&bindlessTextures);
			}

			//MVP
			if (entityList[RenderComponent::parent_ids[i]]->get<MVP>() != nullptr) {
				if (entityList[RenderComponent::parent_ids[i]]->get<MVP>()->enable == true) {
					commandBuffer[currentFrame].commandBuffer[0].pushDescriptorSetKHR(vk::PipelineBindPoint::eGraphics, pipelineLayout, 0,
				   entityList[RenderComponent::parent_ids[i]]->get<MVP>()->uniformBuffer.descriptorWrite, _window->getDLDI());
				}
			}else {
				commandBuffer[currentFrame].commandBuffer[0].pushDescriptorSetKHR(vk::PipelineBindPoint::eGraphics, pipelineLayout, 0,
				mvp->uniformBuffer.descriptorWrite, _window->getDLDI());
			}

			if (entityList[RenderComponent::parent_ids[i]]->get<RenderComponent>()->get<Shading>() != nullptr) {
				if (entityList[RenderComponent::parent_ids[i]]->get<RenderComponent>()->get<Shading>()->enable) {
					commandBuffer[currentFrame].commandBuffer[0].pushDescriptorSetKHR(vk::PipelineBindPoint::eGraphics, pipelineLayout, 0,
					entityList[RenderComponent::parent_ids[i]]->get<RenderComponent>()->get<Shading>()->uniformBuffer.descriptorWrite, _window->getDLDI());
				}
			}else {
				commandBuffer[currentFrame].commandBuffer[0].pushDescriptorSetKHR(vk::PipelineBindPoint::eGraphics, pipelineLayout, 0,
				shading->uniformBuffer.descriptorWrite, _window->getDLDI());
			}


			commandBuffer[currentFrame].commandBuffer[0].setVertexInputEXT(
				entityList[RenderComponent::parent_ids[i]]->get<RenderComponent>()->vertexInputBindingDescription,
				entityList[RenderComponent::parent_ids[i]]->get<RenderComponent>()->vertexInputAttribute,
				_window->getDLDI());

			vk::DeviceSize offset[] = {0};
			commandBuffer[currentFrame].commandBuffer[0].bindVertexBuffers(0, 1, &entityList[RenderComponent::parent_ids[i]]->get<RenderComponent>()->vertexBuffer.buffer, offset);
			// commandBuffer[currentFrame].commandBuffer[0].bindVertexBuffers(0, 1, &vertexBuffer.vertexBuffer.buffer, offsets);
			commandBuffer[currentFrame].commandBuffer[0].bindIndexBuffer(entityList[RenderComponent::parent_ids[i]]->get<RenderComponent>()->indexBuffer.buffer,0,vk::IndexType::eUint32);
			commandBuffer[currentFrame].commandBuffer[0].drawIndexed(entityList[RenderComponent::parent_ids[i]]->get<RenderComponent>()->indexCount, 1, 0, 0, 0);
		}

	}
}
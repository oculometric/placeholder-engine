#include <graphics.h>

#include <Vulkan/vulkan.hpp>
#include <iostream>

using namespace PEngine;
using namespace std;

Material::Material(Shader* _shader, bool backface_cull, bool draw_wireframe, bool depth_write_enable, bool depth_test_enable)
{
	shader = _shader;
	pipeline = shader->createPipeline(backface_cull, draw_wireframe, depth_write_enable, depth_test_enable);
	uniforms = new UniformBuffer(2, shader->getDescriptorSetLayout(), shader->getUniformBufferSize());
}

Material::~Material()
{
	shader = nullptr;
	vkDestroyPipeline(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkPipeline>(pipeline), nullptr);
	delete uniforms;
	uniforms = nullptr;
}

void Material::bind(GPUHandle command_buffer, uint32_t frame_index) const
{
	vkCmdBindPipeline(static_cast<VkCommandBuffer>(command_buffer), VK_PIPELINE_BIND_POINT_GRAPHICS, static_cast<VkPipeline>(pipeline));
	shader->bind(command_buffer, frame_index);
	uniforms->bind(command_buffer, frame_index);
}

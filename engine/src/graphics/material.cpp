#include <graphics.h>

#include <Vulkan/vulkan.hpp>
#include <iostream>

using namespace PEngine;
using namespace std;

Material::Material(Shader* shader, bool backfaceCull, bool drawWireframe, bool depthWriteEnable, bool depthTestEnable)
{
	if (!shader)
		return;
	m_shader = shader;
	m_pipeline = m_shader->CreatePipeline(backfaceCull, drawWireframe, depthWriteEnable, depthTestEnable);
	m_uniforms = new UniformBuffer(2, m_shader->GetDescriptorSetLayout(), m_shader->GetUniformBufferSize());
}

Material::~Material()
{
	if (!m_shader)
		return;
	m_shader = nullptr;
	vkDestroyPipeline(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkPipeline>(m_pipeline), nullptr);
	delete m_uniforms;
	m_uniforms = nullptr;
}

void Material::Bind(GPUHandle commandBuffer, uint32_t frameIndex) const
{
	if (!m_shader)
		return;
	vkCmdBindPipeline(static_cast<VkCommandBuffer>(commandBuffer), VK_PIPELINE_BIND_POINT_GRAPHICS, static_cast<VkPipeline>(m_pipeline));
	m_shader->Bind(commandBuffer, frameIndex);
	m_uniforms->Bind(commandBuffer, frameIndex);
}

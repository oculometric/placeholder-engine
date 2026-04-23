#include <graphics.h>
#include <logger.h>

#include <vulkan/vulkan.hpp>
#include <iostream>

using namespace PEngine;
using namespace std;

Material::Material(shared_ptr<Shader> shader, bool backfaceCull, bool drawWireframe, bool depthWriteEnable, bool depthTestEnable, shared_ptr<RenderPass> renderPass)
{
	if (!shader)
		return;
	m_shader = shader;
	m_pipeline = m_shader->CreatePipeline(backfaceCull, drawWireframe, depthWriteEnable, depthTestEnable,
		renderPass ? renderPass->GetHandle() : RenderServer::GetRenderPass());
	m_debugPipeline = m_shader->CreatePipeline(false, true, depthWriteEnable, depthTestEnable,
		renderPass ? renderPass->GetHandle() : RenderServer::GetRenderPass());
	if (renderPass)
		m_wireframeAllowed = false;
	m_uniforms = make_unique<UniformBuffer>(2, m_shader->GetDescriptorSetLayout(), m_shader->GetUniformBufferSize());
}

Material::~Material()
{
	m_shader.reset();
    RenderServer::WaitIdle();
	if (m_pipeline)
		vkDestroyPipeline(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkPipeline>(m_pipeline), nullptr);
	if (m_debugPipeline)
		vkDestroyPipeline(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkPipeline>(m_debugPipeline), nullptr);
	m_uniforms.reset();
}

void Material::Bind(GPUHandle commandBuffer, uint32_t frameIndex) const
{
	if (!m_shader)
		return;
	if (RenderServer::GetDrawWireframe() && m_wireframeAllowed)
		vkCmdBindPipeline(static_cast<VkCommandBuffer>(commandBuffer), VK_PIPELINE_BIND_POINT_GRAPHICS, static_cast<VkPipeline>(m_debugPipeline));
	else
		vkCmdBindPipeline(static_cast<VkCommandBuffer>(commandBuffer), VK_PIPELINE_BIND_POINT_GRAPHICS, static_cast<VkPipeline>(m_pipeline));
	m_shader->Bind(commandBuffer, frameIndex);
	m_uniforms->Bind(commandBuffer, frameIndex);
}

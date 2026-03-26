#include <graphics.h>

#include <logger.h>
#include <iostream>
#include <array>
#include <vulkan/vulkan.hpp>

using namespace PEngine;
using namespace std;

RenderPass::RenderPass(shared_ptr<Swapchain> swapchain)
{
	m_swapchain = swapchain;
	m_extent = m_swapchain->GetExtent();

	CreateRenderPass();
	CreateResources();

	
}

RenderPass::RenderPass(glm::u32vec2 extent)
{
	m_extent = extent;

	CreateRenderPass();
	CreateResources();

}

RenderPass::~RenderPass()
{
	DestroyResources();

    RenderServer::WaitIdle();
	vkDestroyRenderPass(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkRenderPass>(m_renderPass), nullptr);
	m_swapchain = nullptr;
}

std::shared_ptr<Texture> RenderPass::GetImage(size_t texture) const
{
	if (m_swapchain)
	{
		LOG_ERROR("GetImage is not allowed on swapchain-based render passes.");
		return nullptr;
	}
	if (texture == 0)
		return m_screenTexture;
	else if (texture == 1)
		return m_depthTexture;
	else
	{
		LOG_ERROR("GetImage called with an invalid texture index.");
		return nullptr;
	}
}

void RenderPass::Resize(const glm::u32vec2 extent)
{
	DestroyResources();

	m_extent = extent;

	CreateResources();

	RenderServer::TriggerResizeEvent();
}

void RenderPass::Begin(GPUHandle commandBuffer, uint32_t frameIndex) const
{
	VkRenderPassBeginInfo renderPassBeginInfo{ };
	renderPassBeginInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
	renderPassBeginInfo.renderPass = static_cast<VkRenderPass>(m_renderPass);
	renderPassBeginInfo.framebuffer = static_cast<VkFramebuffer>(m_framebuffers[frameIndex % m_framebuffers.size()]);
	renderPassBeginInfo.renderArea.offset = { 0, 0 };
	renderPassBeginInfo.renderArea.extent = { m_extent.x, m_extent.y };
	array<VkClearValue, 2> clear_values =
	{
		VkClearValue{ { 1, 0, 1 } },
		VkClearValue{ { 1.0f, 0 } }
	};
	renderPassBeginInfo.clearValueCount = static_cast<uint32_t>(clear_values.size());
	renderPassBeginInfo.pClearValues = clear_values.data();
	vkCmdBeginRenderPass(static_cast<VkCommandBuffer>(commandBuffer), &renderPassBeginInfo, VK_SUBPASS_CONTENTS_INLINE);

	VkRect2D scissor{ };
	scissor.offset = { 0, 0 };
	scissor.extent = { m_extent.x, m_extent.y };
	VkViewport viewport{ };
	viewport.x = 0.0f;
	viewport.y = 0.0f;
	viewport.width = static_cast<float>(scissor.extent.width);
	viewport.height = static_cast<float>(scissor.extent.height);
	viewport.minDepth = 0.0f;
	viewport.maxDepth = 1.0f;
	vkCmdSetViewport(static_cast<VkCommandBuffer>(commandBuffer), 0, 1, &viewport);
	vkCmdSetScissor(static_cast<VkCommandBuffer>(commandBuffer), 0, 1, &scissor);
}

void RenderPass::DestroyResources()
{
    RenderServer::WaitIdle();
	for (GPUHandle framebuffer : m_framebuffers)
		vkDestroyFramebuffer(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkFramebuffer>(framebuffer), nullptr);
	m_depthTexture.reset();
	m_screenTexture.reset();
}

void RenderPass::CreateResources()
{
	m_depthTexture = make_shared<Texture>(m_extent, TEXTURE_TYPE_DEPTH);

	if (m_swapchain)
	{
#if !defined(XR_RENDERING)
		m_framebuffers.resize(m_swapchain->GetImageCount());
		for (size_t i = 0; i < m_framebuffers.size(); ++i)
		{
			array<VkImageView, 2> imageAttachments = 
			{
				static_cast<VkImageView>(m_swapchain->GetImageView(static_cast<uint32_t>(i))),
				static_cast<VkImageView>(m_depthTexture->GetView())
			};

			VkFramebufferCreateInfo framebufferCreateInfo{ };
			framebufferCreateInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
			framebufferCreateInfo.renderPass = static_cast<VkRenderPass>(m_renderPass);
			framebufferCreateInfo.attachmentCount = static_cast<uint32_t>(imageAttachments.size());
			framebufferCreateInfo.pAttachments = imageAttachments.data();
			framebufferCreateInfo.width = m_extent.x;
			framebufferCreateInfo.height = m_extent.y;
			framebufferCreateInfo.layers = 1;

			if (vkCreateFramebuffer(static_cast<VkDevice>(RenderServer::GetDevice()), &framebufferCreateInfo, nullptr, reinterpret_cast<VkFramebuffer*>(&m_framebuffers[i])) != VK_SUCCESS)
				LOG_CRITICAL("vkCreateFramebuffer failed!");
		}
#else
		//static_assert(false, "Swapchain render passes are not supported in XR rendering.");
#endif
	}
	else
	{
		m_screenTexture = make_unique<Texture>(m_extent, TEXTURE_TYPE_SRGBA);
		m_framebuffers.resize(1);
		array<VkImageView, 2> imageAttachments =
		{
			static_cast<VkImageView>(m_screenTexture->GetView()),
			static_cast<VkImageView>(m_depthTexture->GetView())
		};

		VkFramebufferCreateInfo framebufferCreateInfo{ };
		framebufferCreateInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
		framebufferCreateInfo.renderPass = static_cast<VkRenderPass>(m_renderPass);
		framebufferCreateInfo.attachmentCount = static_cast<uint32_t>(imageAttachments.size());
		framebufferCreateInfo.pAttachments = imageAttachments.data();
		framebufferCreateInfo.width = m_extent.x;
		framebufferCreateInfo.height = m_extent.y;
		framebufferCreateInfo.layers = 1;

		if (vkCreateFramebuffer(static_cast<VkDevice>(RenderServer::GetDevice()), &framebufferCreateInfo, nullptr, reinterpret_cast<VkFramebuffer*>(&m_framebuffers[0])) != VK_SUCCESS)
			LOG_CRITICAL("vkCreateFramebuffer failed!");
	}
}

void RenderPass::CreateRenderPass()
{
	vector<VkAttachmentDescription> attachments;
	VkAttachmentDescription colourAttachment{ };
	colourAttachment.format = m_swapchain ? static_cast<VkFormat>(Swapchain::GetSwapchainImageFormat()) : VK_FORMAT_R8G8B8A8_SRGB;
	colourAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
	colourAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
	colourAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
	colourAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
	colourAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
	colourAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
	colourAttachment.finalLayout = m_swapchain ? VK_IMAGE_LAYOUT_PRESENT_SRC_KHR : VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
	attachments.push_back(colourAttachment);

	VkAttachmentDescription depthAttachment{ };
	depthAttachment.format = static_cast<VkFormat>(Swapchain::GetDepthImageFormat());
	depthAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
	depthAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
	depthAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
	depthAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
	depthAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_STORE;
	depthAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
	depthAttachment.finalLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
	attachments.push_back(depthAttachment);

	VkAttachmentReference colourAttachmentRef{ };
	colourAttachmentRef.attachment = 0;
	colourAttachmentRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

	VkAttachmentReference depthAttachmentRef{ };
	depthAttachmentRef.attachment = 1;
	depthAttachmentRef.layout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

	VkSubpassDescription subpass{ };
	subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
	subpass.colorAttachmentCount = 1;
	subpass.pColorAttachments = &colourAttachmentRef;
	subpass.pDepthStencilAttachment = &depthAttachmentRef;

	vector<VkSubpassDependency> dependencies;
	VkSubpassDependency dependency{ };
	dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
	dependency.dstSubpass = 0;
	dependency.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
	dependency.srcStageMask |= VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
	dependency.srcAccessMask = 0;
	dependency.srcAccessMask |= VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
	dependency.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
	dependency.dstStageMask |= VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
	dependency.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
	dependency.dstAccessMask |= VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
	
	dependencies.push_back(dependency);

	if (!m_swapchain)
	{
		VkSubpassDependency dependency2{ };
		dependency2.srcSubpass = 0;
		dependency2.dstSubpass = VK_SUBPASS_EXTERNAL;
		dependency2.srcStageMask = dependency.dstStageMask;
		dependency2.srcAccessMask = dependency.dstAccessMask;
		dependency2.dstStageMask = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
		dependency2.dstAccessMask = VK_ACCESS_MEMORY_READ_BIT;
		dependency2.dependencyFlags = VK_DEPENDENCY_BY_REGION_BIT;
		dependencies.push_back(dependency2);
	}

	VkRenderPassCreateInfo renderPassCreateInfo{ };
	renderPassCreateInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
	renderPassCreateInfo.attachmentCount = static_cast<uint32_t>(attachments.size());
	renderPassCreateInfo.pAttachments = attachments.data();
	renderPassCreateInfo.subpassCount = 1;
	renderPassCreateInfo.pSubpasses = &subpass;
	renderPassCreateInfo.dependencyCount = static_cast<uint32_t>(dependencies.size());
	renderPassCreateInfo.pDependencies = dependencies.data();

	if (vkCreateRenderPass(static_cast<VkDevice>(RenderServer::GetDevice()), &renderPassCreateInfo, nullptr, reinterpret_cast<VkRenderPass*>(&m_renderPass)) != VK_SUCCESS)
		LOG_CRITICAL("vkCreateRenderPass failed!");
}

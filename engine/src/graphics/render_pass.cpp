#include <graphics.h>

#include <logger.h>
#include <iostream>
#include <array>
#include <Vulkan/vulkan.hpp>

using namespace PEngine;
using namespace std;

RenderPass::RenderPass(Swapchain* _swapchain)
{
	swapchain = _swapchain;
	extent = swapchain->getExtent();

	createRenderPass();
	createResources();
}

RenderPass::RenderPass(glm::u32vec2 _extent)
{
	extent = _extent;

	createRenderPass();
	createResources();
}

RenderPass::~RenderPass()
{
	destroyResources();

	vkDestroyRenderPass(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkRenderPass>(render_pass), nullptr);
	swapchain = nullptr;
}

void RenderPass::resize(const glm::u32vec2 _extent)
{
	destroyResources();

	extent = _extent;

	createResources();
}

void RenderPass::begin(GPUHandle command_buffer, uint32_t frame_index) const
{
	VkRenderPassBeginInfo render_pass_begin_info{ };
	render_pass_begin_info.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
	render_pass_begin_info.renderPass = static_cast<VkRenderPass>(render_pass);
	render_pass_begin_info.framebuffer = static_cast<VkFramebuffer>(framebuffers[frame_index % framebuffers.size()]);
	render_pass_begin_info.renderArea.offset = { 0, 0 };
	render_pass_begin_info.renderArea.extent = { extent.x, extent.y };
	array<VkClearValue, 2> clear_values =
	{
		VkClearValue{ { 1, 0, 1 } },
		VkClearValue{ { 1.0f, 0 } }
	};
	render_pass_begin_info.clearValueCount = static_cast<uint32_t>(clear_values.size());
	render_pass_begin_info.pClearValues = clear_values.data();
	vkCmdBeginRenderPass(static_cast<VkCommandBuffer>(command_buffer), &render_pass_begin_info, VK_SUBPASS_CONTENTS_INLINE);

	VkRect2D scissor{ };
	scissor.offset = { 0, 0 };
	scissor.extent = { extent.x, extent.y };
	VkViewport viewport{ };
	viewport.x = 0.0f;
	viewport.y = 0.0f;
	viewport.width = static_cast<float>(scissor.extent.width);
	viewport.height = static_cast<float>(scissor.extent.height);
	viewport.minDepth = 0.0f;
	viewport.maxDepth = 1.0f;
	vkCmdSetViewport(static_cast<VkCommandBuffer>(command_buffer), 0, 1, &viewport);
	vkCmdSetScissor(static_cast<VkCommandBuffer>(command_buffer), 0, 1, &scissor);
}

void RenderPass::destroyResources()
{
	for (GPUHandle framebuffer : framebuffers)
		vkDestroyFramebuffer(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkFramebuffer>(framebuffer), nullptr);
	delete depth_texture;
	depth_texture = nullptr;
	if (screen_texture)
	{
		delete screen_texture;
		screen_texture = nullptr;
	}
}

void RenderPass::createResources()
{
	depth_texture = new Texture(extent, TEXTURE_TYPE_DEPTH);

	if (swapchain)
	{
		framebuffers.resize(swapchain->getImageCount());
		for (size_t i = 0; i < framebuffers.size(); ++i)
		{
			array<VkImageView, 2> image_attachments = 
			{
				static_cast<VkImageView>(swapchain->getImageView(static_cast<uint32_t>(i))),
				static_cast<VkImageView>(depth_texture->getView())
			};

			VkFramebufferCreateInfo framebuffer_create_info{ };
			framebuffer_create_info.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
			framebuffer_create_info.renderPass = static_cast<VkRenderPass>(render_pass);
			framebuffer_create_info.attachmentCount = static_cast<uint32_t>(image_attachments.size());
			framebuffer_create_info.pAttachments = image_attachments.data();
			framebuffer_create_info.width = extent.x;
			framebuffer_create_info.height = extent.y;
			framebuffer_create_info.layers = 1;

			if (vkCreateFramebuffer(static_cast<VkDevice>(RenderServer::getDevice()), &framebuffer_create_info, nullptr, reinterpret_cast<VkFramebuffer*>(&framebuffers[i])) != VK_SUCCESS)
				Logger::logMessage(Logger::HEAVY_ERROR, "vkCreateFramebuffer failed!");
		}
	}
	else
	{
		framebuffers.resize(1);
		array<VkImageView, 2> image_attachments =
		{
			static_cast<VkImageView>(screen_texture->getView()),
			static_cast<VkImageView>(depth_texture->getView())
		};

		VkFramebufferCreateInfo framebuffer_create_info{ };
		framebuffer_create_info.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
		framebuffer_create_info.renderPass = static_cast<VkRenderPass>(render_pass);
		framebuffer_create_info.attachmentCount = static_cast<uint32_t>(image_attachments.size());
		framebuffer_create_info.pAttachments = image_attachments.data();
		framebuffer_create_info.width = extent.x;
		framebuffer_create_info.height = extent.y;
		framebuffer_create_info.layers = 1;

		if (vkCreateFramebuffer(static_cast<VkDevice>(RenderServer::getDevice()), &framebuffer_create_info, nullptr, reinterpret_cast<VkFramebuffer*>(&framebuffers[0])) != VK_SUCCESS)
			Logger::logMessage(Logger::HEAVY_ERROR, "vkCreateFramebuffer failed!");
	}
}

void RenderPass::createRenderPass()
{
	vector<VkAttachmentDescription> attachments;
	VkAttachmentDescription colour_attachment{ };
	colour_attachment.format = static_cast<VkFormat>(Swapchain::getSwapchainImageFormat());
	colour_attachment.samples = VK_SAMPLE_COUNT_1_BIT;
	colour_attachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
	colour_attachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
	colour_attachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
	colour_attachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
	colour_attachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
	colour_attachment.finalLayout = swapchain ? VK_IMAGE_LAYOUT_PRESENT_SRC_KHR : VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
	attachments.push_back(colour_attachment);

	VkAttachmentDescription depth_attachment{ };
	depth_attachment.format = static_cast<VkFormat>(Swapchain::getDepthImageFormat());
	depth_attachment.samples = VK_SAMPLE_COUNT_1_BIT;
	depth_attachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
	depth_attachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
	depth_attachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
	depth_attachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_STORE;
	depth_attachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
	depth_attachment.finalLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
	attachments.push_back(depth_attachment);

	VkAttachmentReference colour_attachment_ref{ };
	colour_attachment_ref.attachment = 0;
	colour_attachment_ref.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

	VkAttachmentReference depth_attachment_ref{ };
	depth_attachment_ref.attachment = 1;
	depth_attachment_ref.layout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

	VkSubpassDescription subpass{ };
	subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
	subpass.colorAttachmentCount = 1;
	subpass.pColorAttachments = &colour_attachment_ref;
	subpass.pDepthStencilAttachment = &depth_attachment_ref;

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

	if (!swapchain)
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

	VkRenderPassCreateInfo render_pass_create_info{ };
	render_pass_create_info.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
	render_pass_create_info.attachmentCount = static_cast<uint32_t>(attachments.size());
	render_pass_create_info.pAttachments = attachments.data();
	render_pass_create_info.subpassCount = 1;
	render_pass_create_info.pSubpasses = &subpass;
	render_pass_create_info.dependencyCount = static_cast<uint32_t>(dependencies.size());
	render_pass_create_info.pDependencies = dependencies.data();

	if (vkCreateRenderPass(static_cast<VkDevice>(RenderServer::getDevice()), &render_pass_create_info, nullptr, reinterpret_cast<VkRenderPass*>(&render_pass)) != VK_SUCCESS)
		Logger::logMessage(Logger::HEAVY_ERROR, "vkCreateRenderPass failed!");
}

#include <graphics.h>

#include <logger.h>
#include <vulkan/vulkan.hpp>
#include <algorithm>
#include <iostream>

using namespace PEngine;
using namespace std;

Swapchain::Swapchain(const glm::u32vec2 extent, const GPUHandle surface, uint32_t graphicsQueue, uint32_t presentQueue, uint32_t imageCount, uint32_t format, uint32_t colourSpace)
{
    // calculate actual swapchain parameters
    m_extent = extent;
    m_surface = surface;
    m_format = format;

    VkSwapchainCreateInfoKHR* info = new VkSwapchainCreateInfoKHR();
    m_createInfo = info;
    info->sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
    info->surface = static_cast<VkSurfaceKHR>(m_surface);
    info->minImageCount = imageCount;
    info->imageFormat = static_cast<VkFormat>(m_format);
    info->imageColorSpace = static_cast<VkColorSpaceKHR>(colourSpace);

    VkSurfaceCapabilitiesKHR capabilities;
    vkGetPhysicalDeviceSurfaceCapabilitiesKHR(static_cast<VkPhysicalDevice>(RenderServer::GetPhysicalDevice()), static_cast<VkSurfaceKHR>(RenderServer::GetSurface()), &capabilities);
    if (capabilities.currentExtent.width != numeric_limits<uint32_t>::max())
        info->imageExtent = { capabilities.currentExtent.width, capabilities.currentExtent.height };
    else
    {
        VkExtent2D actual_extent = { extent.x, extent.y };
        actual_extent.width = clamp(actual_extent.width, capabilities.minImageExtent.width, capabilities.maxImageExtent.width);
        actual_extent.height = clamp(actual_extent.height, capabilities.minImageExtent.height, capabilities.maxImageExtent.height);

        info->imageExtent = actual_extent;
    }

    info->imageArrayLayers = 1;
    info->imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    m_queueFamilies[0] = graphicsQueue;
    m_queueFamilies[1] = presentQueue;
    if (graphicsQueue != presentQueue)
    {
        info->imageSharingMode = VK_SHARING_MODE_CONCURRENT;
        info->queueFamilyIndexCount = 2;
        info->pQueueFamilyIndices = m_queueFamilies.data();
    }
    else
    {
        info->imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
        info->queueFamilyIndexCount = 0;
        info->pQueueFamilyIndices = nullptr;
    }

    info->preTransform = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR;
    info->compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    info->presentMode = VK_PRESENT_MODE_FIFO_KHR;
    info->clipped = VK_TRUE;
    info->oldSwapchain = VK_NULL_HANDLE;

    // create the swapchain
    if (vkCreateSwapchainKHR(static_cast<VkDevice>(RenderServer::GetDevice()), info, nullptr, reinterpret_cast<VkSwapchainKHR*>(&m_swapchain)) != VK_SUCCESS)
        LOG_CRITICAL("vkCreateSwapchainKHR failed!");
    CreateImageViews();
}

Swapchain::~Swapchain()
{
    RenderServer::WaitIdle();
    delete reinterpret_cast<VkSwapchainCreateInfoKHR*>(m_createInfo);
    for (const auto imageView : m_imageViews)
        vkDestroyImageView(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkImageView>(imageView), nullptr);
    vkDestroySwapchainKHR(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkSwapchainKHR>(m_swapchain), nullptr);
}

uint32_t Swapchain::GetSwapchainImageFormat()
{
    return VK_FORMAT_B8G8R8A8_SRGB;
}

uint32_t Swapchain::GetDepthImageFormat()
{
    return VK_FORMAT_D32_SFLOAT;
}

void Swapchain::Resize(const glm::u32vec2 extent)
{
    RenderServer::WaitIdle();
    for (const auto imageView : m_imageViews)
        vkDestroyImageView(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkImageView>(imageView), nullptr);
    vkDestroySwapchainKHR(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkSwapchainKHR>(m_swapchain), nullptr);
    
    VkSwapchainCreateInfoKHR* info = reinterpret_cast<VkSwapchainCreateInfoKHR*>(m_createInfo);

    VkSurfaceCapabilitiesKHR capabilities;
    vkGetPhysicalDeviceSurfaceCapabilitiesKHR(static_cast<VkPhysicalDevice>(RenderServer::GetPhysicalDevice()), static_cast<VkSurfaceKHR>(RenderServer::GetSurface()), &capabilities);
    if (capabilities.currentExtent.width != numeric_limits<uint32_t>::max())
        info->imageExtent = { capabilities.currentExtent.width, capabilities.currentExtent.height };
    else
    {
        VkExtent2D actual_extent = { extent.x, extent.y };
        actual_extent.width = clamp(actual_extent.width, capabilities.minImageExtent.width, capabilities.maxImageExtent.width);
        actual_extent.height = clamp(actual_extent.height, capabilities.minImageExtent.height, capabilities.maxImageExtent.height);

        info->imageExtent = actual_extent;
    }
    m_extent = { info->imageExtent.width, info->imageExtent.height };

    if (vkCreateSwapchainKHR(static_cast<VkDevice>(RenderServer::GetDevice()), info, nullptr, reinterpret_cast<VkSwapchainKHR*>(&m_swapchain)) != VK_SUCCESS)
        LOG_CRITICAL("vkCreateSwapchainKHR failed!");
    CreateImageViews();
}

void Swapchain::EnableVsync(bool enabled)
{
    RenderServer::WaitIdle();

    for (const auto imageView : m_imageViews)
        vkDestroyImageView(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkImageView>(imageView), nullptr);
    vkDestroySwapchainKHR(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkSwapchainKHR>(m_swapchain), nullptr);

    VkSwapchainCreateInfoKHR* info = reinterpret_cast<VkSwapchainCreateInfoKHR*>(m_createInfo);

    // uint32_t presentModeCount;
    // vector<VkPresentModeKHR> presentModes;
    // vkGetPhysicalDeviceSurfacePresentModesKHR(static_cast<VkPhysicalDevice>(RenderServer::GetPhysicalDevice()), static_cast<VkSurfaceKHR>(RenderServer::GetSurface()), &presentModeCount, nullptr);
    // if (presentModeCount != 0)
    // {
    //   presentModes.resize(presentModeCount);
    //   vkGetPhysicalDeviceSurfacePresentModesKHR(static_cast<VkPhysicalDevice>(RenderServer::GetPhysicalDevice()), static_cast<VkSurfaceKHR>(RenderServer::GetSurface()), &presentModeCount, presentModes.data());
    // }
    info->presentMode = enabled ? VK_PRESENT_MODE_FIFO_KHR : VK_PRESENT_MODE_IMMEDIATE_KHR;

    if (vkCreateSwapchainKHR(static_cast<VkDevice>(RenderServer::GetDevice()), info, nullptr, reinterpret_cast<VkSwapchainKHR*>(&m_swapchain)) != VK_SUCCESS)
        LOG_CRITICAL("vkCreateSwapchainKHR failed!");
    CreateImageViews();
}

bool Swapchain::GetVsync()
{
    VkSwapchainCreateInfoKHR* info = reinterpret_cast<VkSwapchainCreateInfoKHR*>(m_createInfo);
    return info->presentMode == VK_PRESENT_MODE_FIFO_KHR;
}

void Swapchain::CreateImageViews()
{
    // retrieve images
    uint32_t imageCount = 0;
    vkGetSwapchainImagesKHR(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkSwapchainKHR>(m_swapchain), &imageCount, nullptr);
    m_images.resize(imageCount);
    vkGetSwapchainImagesKHR(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkSwapchainKHR>(m_swapchain), &imageCount, reinterpret_cast<VkImage*>(m_images.data()));

    // create image views
    m_imageViews.resize(imageCount);
    for (size_t i = 0; i < m_imageViews.size(); ++i)
    {
        VkImageViewCreateInfo viewCreateInfo{ };
        viewCreateInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        viewCreateInfo.image = static_cast<VkImage>(m_images[i]);
        viewCreateInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
        viewCreateInfo.format = static_cast<VkFormat>(m_format);
        viewCreateInfo.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
        viewCreateInfo.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
        viewCreateInfo.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
        viewCreateInfo.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
        viewCreateInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        viewCreateInfo.subresourceRange.baseMipLevel = 0;
        viewCreateInfo.subresourceRange.levelCount = 1;
        viewCreateInfo.subresourceRange.baseArrayLayer = 0;
        viewCreateInfo.subresourceRange.layerCount = 1;

        if (vkCreateImageView(static_cast<VkDevice>(RenderServer::GetDevice()), &viewCreateInfo, nullptr, reinterpret_cast<VkImageView*>(&m_imageViews[i])) != VK_SUCCESS)
            LOG_CRITICAL("vkCreateImageView failed!");
    }
}

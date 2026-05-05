#include <graphics.h>

#include <logger.h>
#include <vulkan/vulkan.hpp>
#include <algorithm>
#include <iostream>
#if defined(XR_RENDERING)
#include <xr_graphics.h>
#include "xr_helper.h"
#endif

using namespace PEngine;
using namespace std;

#if !defined(XR_RENDERING)
Swapchain::Swapchain(const glm::u32vec2 extent, uint32_t imageCount, uint32_t format, uint32_t colourSpace)
{
    // calculate actual swapchain parameters
    m_extent = extent;
    m_format = format;
    m_colourSpace = colourSpace;
    m_imageCount = imageCount;

    CreateSwapchain();
    CreateImageViews();
}

#else

Swapchain::Swapchain(const glm::u32vec2 extent)
{
    m_extent = extent;
    CreateSwapchain();
    CreateImageViews();
}
#endif

Swapchain::~Swapchain()
{
    DestroyEverything();
}

uint32_t Swapchain::GetSwapchainImageFormat()
{
#if defined(XR_RENDERING)
    return VK_FORMAT_R8G8B8A8_SRGB;
#else
    return VK_FORMAT_B8G8R8A8_UNORM;
#endif
}

uint32_t Swapchain::GetDepthImageFormat()
{
    return VK_FORMAT_D32_SFLOAT;
}

void Swapchain::Resize(const glm::u32vec2 extent)
{
    DestroyEverything();
    m_extent = extent;
    CreateSwapchain();
    CreateImageViews();

    RenderServer::TriggerResizeEvent();
}

void Swapchain::EnableVsync(bool enabled)
{
    DestroyEverything();
    m_vsyncEnabled = enabled;
    CreateSwapchain();
    CreateImageViews();
}

bool Swapchain::GetVsync()
{
    return m_vsyncEnabled;
}

#if defined(XR_RENDERING)
pair<uint32_t, uint32_t> Swapchain::AcquireImageIndices(uint32_t viewIndex)
{
    XrSwapchain colourSwapchain = static_cast<XrSwapchain>(m_swapchains[(viewIndex * 2) + 0]);
    XrSwapchain depthSwapchain = static_cast<XrSwapchain>(m_swapchains[(viewIndex * 2) + 1]);
    uint32_t colourImageIndex = 0;
    uint32_t depthImageIndex = 0;
    XrSwapchainImageAcquireInfo acquireInfo{ };
    acquireInfo.type = XR_TYPE_SWAPCHAIN_IMAGE_ACQUIRE_INFO;
    xrAcquireSwapchainImage(colourSwapchain, &acquireInfo, &colourImageIndex);
    xrAcquireSwapchainImage(depthSwapchain, &acquireInfo, &depthImageIndex);

    XrSwapchainImageWaitInfo waitInfo{ };
    waitInfo.type = XR_TYPE_SWAPCHAIN_IMAGE_WAIT_INFO;
    waitInfo.timeout = XR_INFINITE_DURATION;
    xrWaitSwapchainImage(colourSwapchain, &waitInfo);
    xrWaitSwapchainImage(depthSwapchain, &waitInfo);

    return { colourImageIndex, depthImageIndex };
}

GPUHandle Swapchain::GetSwapchain(uint32_t index)
{
    return m_swapchains[index];
}

GPUHandle Swapchain::GetImage(uint32_t index, bool depthSwapchain, uint32_t view) const
{
    return m_images[index + (m_imageCount * depthSwapchain) + (view * (m_imageCount * 2))];
}

GPUHandle Swapchain::GetImageView(uint32_t image, bool depthSwapchain, uint32_t view) const
{
    return m_imageViews[image + (m_imageCount * depthSwapchain) + (view * (m_imageCount * 2))];
}
#endif

void Swapchain::CreateSwapchain()
{
#if !defined(XR_RENDERING)
    VkSwapchainCreateInfoKHR info{ };
    info.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
    info.surface = static_cast<VkSurfaceKHR>(RenderServer::GetSurface());
    info.minImageCount = m_imageCount;
    info.imageFormat = static_cast<VkFormat>(m_format);
    info.imageColorSpace = static_cast<VkColorSpaceKHR>(m_colourSpace);

    VkSurfaceCapabilitiesKHR capabilities;
    vkGetPhysicalDeviceSurfaceCapabilitiesKHR(static_cast<VkPhysicalDevice>(RenderServer::GetPhysicalDevice()), static_cast<VkSurfaceKHR>(RenderServer::GetSurface()), &capabilities);
    if (capabilities.currentExtent.width != numeric_limits<uint32_t>::max())
        info.imageExtent = { capabilities.currentExtent.width, capabilities.currentExtent.height };
    else
    {
        VkExtent2D actual_extent = { m_extent.x, m_extent.y };
        actual_extent.width = clamp(actual_extent.width, capabilities.minImageExtent.width, capabilities.maxImageExtent.width);
        actual_extent.height = clamp(actual_extent.height, capabilities.minImageExtent.height, capabilities.maxImageExtent.height);

        info.imageExtent = actual_extent;
    }
    m_extent = { info.imageExtent.width, info.imageExtent.height };

    info.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_STORAGE_BIT;

    info.imageArrayLayers = 1;
    auto queueFamilies = RenderServer::GetQueueFamilyIndices();
    uint32_t queueFamilyInds[2] = { queueFamilies.m_graphicsFamily.value(), queueFamilies.m_presentFamily.value() };
    if (queueFamilyInds[0] != queueFamilyInds[1])
    {
        info.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
        info.queueFamilyIndexCount = 2;
        info.pQueueFamilyIndices = queueFamilyInds;
    }
    else
    {
        info.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
        info.queueFamilyIndexCount = 0;
        info.pQueueFamilyIndices = nullptr;
    }
    info.preTransform = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR;
    info.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    info.presentMode = m_vsyncEnabled ? VK_PRESENT_MODE_FIFO_KHR : VK_PRESENT_MODE_IMMEDIATE_KHR;
    info.clipped = VK_TRUE;
    info.oldSwapchain = VK_NULL_HANDLE;

    LOG_SUCCESS("creating swapchain: ");
    LOG_SUCCESS("extent: " + std::to_string(m_extent.x) + "x" + std::to_string(m_extent.y));
    LOG_SUCCESS("images: " + std::to_string(m_imageCount));

    // create the swapchain
    VkResult result = vkCreateSwapchainKHR(static_cast<VkDevice>(RenderServer::GetDevice()), &info, nullptr, reinterpret_cast<VkSwapchainKHR*>(&m_swapchain));
    if (result != VK_SUCCESS)
        LOG_CRITICAL("vkCreateSwapchainKHR failed! " + std::to_string(result));
    
    // retrieve images
    m_imageCount = 0;
    vkGetSwapchainImagesKHR(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkSwapchainKHR>(m_swapchain), &m_imageCount, nullptr);
    m_images.resize(m_imageCount);
    vkGetSwapchainImagesKHR(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkSwapchainKHR>(m_swapchain), &m_imageCount, reinterpret_cast<VkImage*>(m_images.data()));
#else
    // create swapchains for XR
    for (size_t eye = 0; eye < 2; ++eye)
    {
        XrSwapchainCreateInfo createInfo{ };
        createInfo.type = XR_TYPE_SWAPCHAIN_CREATE_INFO;
        createInfo.createFlags = 0;
        createInfo.usageFlags = XR_SWAPCHAIN_USAGE_SAMPLED_BIT | XR_SWAPCHAIN_USAGE_COLOR_ATTACHMENT_BIT;
        createInfo.format = Swapchain::GetSwapchainImageFormat();
        createInfo.sampleCount = 1;
        createInfo.width = m_extent.x;
        createInfo.height = m_extent.y;
        createInfo.faceCount = 1;
        createInfo.arraySize = 1;
        createInfo.mipCount = 1;
        XrSwapchain colourSwapchain;
        XrResult result = xrCreateSwapchain(static_cast<XrSession>(RenderServer::GetXRServer()->GetSession()), &createInfo, &colourSwapchain);
        if (result != XR_SUCCESS)
            LOG_CRITICAL("Failed to create XR swapchain " + std::to_string(result));

        createInfo.usageFlags = XR_SWAPCHAIN_USAGE_SAMPLED_BIT | XR_SWAPCHAIN_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT;
        createInfo.format = Swapchain::GetDepthImageFormat();
        XrSwapchain depthSwapchain;
        if (xrCreateSwapchain(static_cast<XrSession>(RenderServer::GetXRServer()->GetSession()), &createInfo, &depthSwapchain) != XR_SUCCESS)
            LOG_CRITICAL("Failed to create XR swapchain");

        m_swapchains[(eye * 2) + 0] = colourSwapchain;
        m_swapchains[(eye * 2) + 1] = depthSwapchain;

        // extract the images
        uint32_t colourSwapchainImageCount = 0;
        xrEnumerateSwapchainImages(colourSwapchain, 0, &colourSwapchainImageCount, nullptr);
        vector<XrSwapchainImageVulkanKHR> colourSwapchainImages;
        colourSwapchainImages.resize(colourSwapchainImageCount, { XR_TYPE_SWAPCHAIN_IMAGE_VULKAN_KHR });
        xrEnumerateSwapchainImages(colourSwapchain, colourSwapchainImageCount, &colourSwapchainImageCount, reinterpret_cast<XrSwapchainImageBaseHeader*>(colourSwapchainImages.data()));
        for (auto& img : colourSwapchainImages)
            m_images.push_back(img.image);

        uint32_t depthSwapchainImageCount = 0;
        xrEnumerateSwapchainImages(depthSwapchain, 0, &depthSwapchainImageCount, nullptr);
        vector<XrSwapchainImageVulkanKHR> depthSwapchainImages;
        depthSwapchainImages.resize(depthSwapchainImageCount, { XR_TYPE_SWAPCHAIN_IMAGE_VULKAN_KHR });
        xrEnumerateSwapchainImages(depthSwapchain, depthSwapchainImageCount, &depthSwapchainImageCount, reinterpret_cast<XrSwapchainImageBaseHeader*>(depthSwapchainImages.data()));
        for (auto& img : depthSwapchainImages)
            m_images.push_back(img.image);
        m_imageCount = colourSwapchainImageCount;
    }
#endif
}

void Swapchain::CreateImageViews()
{
#if !defined(XR_RENDERING)
    // create image views
    m_imageViews.resize(m_imageCount);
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
#else
    // now we create image views
    size_t imageIndex = 0;
    m_imageViews.resize(2 * m_imageCount * 2);
    for (size_t eye = 0; eye < 2; ++eye)
    {
        for (uint32_t j = 0; j < m_imageCount; ++j)
        {
            VkImageViewCreateInfo createInfo{ };
            createInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
            createInfo.image = static_cast<VkImage>(m_images[imageIndex]);
            createInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
            createInfo.format = static_cast<VkFormat>(Swapchain::GetSwapchainImageFormat());
            createInfo.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
            createInfo.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
            createInfo.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
            createInfo.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
            createInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
            createInfo.subresourceRange.baseArrayLayer = 0;
            createInfo.subresourceRange.baseMipLevel = 0;
            createInfo.subresourceRange.layerCount = 1;
            createInfo.subresourceRange.levelCount = 1;
            
            if (vkCreateImageView(static_cast<VkDevice>(RenderServer::GetDevice()), &createInfo, nullptr, reinterpret_cast<VkImageView*>(m_imageViews.data() + imageIndex)) != VK_SUCCESS)
                LOG_CRITICAL("vkCreateImageView failed!");

            ++imageIndex;
        }
        for (uint32_t j = 0; j < m_imageCount; ++j)
        {
            VkImageViewCreateInfo createInfo{ };
            createInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
            createInfo.image = static_cast<VkImage>(m_images[imageIndex]);
            createInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
            createInfo.format = static_cast<VkFormat>(Swapchain::GetDepthImageFormat());
            createInfo.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
            createInfo.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
            createInfo.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
            createInfo.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
            createInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
            createInfo.subresourceRange.baseArrayLayer = 0;
            createInfo.subresourceRange.baseMipLevel = 0;
            createInfo.subresourceRange.layerCount = 1;
            createInfo.subresourceRange.levelCount = 1;
            
            if (vkCreateImageView(static_cast<VkDevice>(RenderServer::GetDevice()), &createInfo, nullptr, reinterpret_cast<VkImageView*>(&m_imageViews[imageIndex])) != VK_SUCCESS)
                LOG_CRITICAL("vkCreateImageView failed!");

            ++imageIndex;
        }
    }
#endif
}

void Swapchain::DestroyEverything()
{
    RenderServer::WaitIdle();
    m_images.clear();
    for (const auto imageView : m_imageViews)
        vkDestroyImageView(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkImageView>(imageView), nullptr);
#if defined(XR_RENDERING)
    for (const auto swapchain : m_swapchains)
        xrDestroySwapchain(static_cast<XrSwapchain>(swapchain));
#else
    vkDestroySwapchainKHR(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkSwapchainKHR>(m_swapchain), nullptr);
#endif
}

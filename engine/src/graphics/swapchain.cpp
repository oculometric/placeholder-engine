#include <graphics.h>

#include <vulkan/vulkan.hpp>
#include <algorithm>
#include <iostream>

using namespace PEngine;
using namespace std;

Swapchain::Swapchain(const glm::u32vec2 _extent, const GPUHandle _surface, uint32_t graphics_queue, uint32_t present_queue, uint32_t image_count, uint32_t _format, uint32_t colour_space)
{
    // calculate actual swapchain parameters
    extent = _extent;
    surface = _surface;
    format = _format;

    VkSwapchainCreateInfoKHR* info = new VkSwapchainCreateInfoKHR();
    create_info = info;
    info->sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
    info->surface = static_cast<VkSurfaceKHR>(surface);
    info->minImageCount = image_count;
    info->imageFormat = static_cast<VkFormat>(format);
    info->imageColorSpace = static_cast<VkColorSpaceKHR>(colour_space);
    info->imageExtent = { extent.x, extent.y };
    info->imageArrayLayers = 1;
    info->imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    queue_families[0] = graphics_queue;
    queue_families[1] = present_queue;
    if (graphics_queue != present_queue)
    {
        info->imageSharingMode = VK_SHARING_MODE_CONCURRENT;
        info->queueFamilyIndexCount = 2;
        info->pQueueFamilyIndices = queue_families.data();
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
    if (vkCreateSwapchainKHR(static_cast<VkDevice>(RenderServer::getDevice()), info, nullptr, reinterpret_cast<VkSwapchainKHR*>(&swapchain)) != VK_SUCCESS)
    {
        cout << "vkCreateSwapchainKHR failed! aborting." << endl;
        exit(0);
    }
    createImageViews();
}

Swapchain::~Swapchain()
{
    delete create_info;
    for (const auto image_view : image_views)
        vkDestroyImageView(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkImageView>(image_view), nullptr);
    vkDestroySwapchainKHR(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkSwapchainKHR>(swapchain), nullptr);
}

uint32_t Swapchain::getSwapchainImageFormat()
{
    return VK_FORMAT_B8G8R8A8_SRGB;
}

uint32_t Swapchain::getDepthImageFormat()
{
    return VK_FORMAT_D32_SFLOAT;
}

void Swapchain::resize(const glm::u32vec2 _extent)
{
    for (const auto image_view : image_views)
        vkDestroyImageView(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkImageView>(image_view), nullptr);
    vkDestroySwapchainKHR(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkSwapchainKHR>(swapchain), nullptr);
    
    VkSwapchainCreateInfoKHR* info = reinterpret_cast<VkSwapchainCreateInfoKHR*>(create_info);
    info->imageExtent = { extent.x, extent.y };

    if (vkCreateSwapchainKHR(static_cast<VkDevice>(RenderServer::getDevice()), info, nullptr, reinterpret_cast<VkSwapchainKHR*>(&swapchain)) != VK_SUCCESS)
    {
        cout << "vkCreateSwapchainKHR failed! abort." << endl;
        exit(0);
    }
    createImageViews();
}

void Swapchain::createImageViews()
{
    // retrieve images
    uint32_t image_count = 0;
    vkGetSwapchainImagesKHR(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkSwapchainKHR>(swapchain), &image_count, nullptr);
    images.resize(image_count);
    vkGetSwapchainImagesKHR(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkSwapchainKHR>(swapchain), &image_count, reinterpret_cast<VkImage*>(images.data()));

    // create image views
    image_views.resize(image_count);
    for (size_t i = 0; i < image_views.size(); ++i)
    {
        VkImageViewCreateInfo view_create_info{ };
        view_create_info.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        view_create_info.image = static_cast<VkImage>(images[i]);
        view_create_info.viewType = VK_IMAGE_VIEW_TYPE_2D;
        view_create_info.format = static_cast<VkFormat>(format);
        view_create_info.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
        view_create_info.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
        view_create_info.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
        view_create_info.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
        view_create_info.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        view_create_info.subresourceRange.baseMipLevel = 0;
        view_create_info.subresourceRange.levelCount = 1;
        view_create_info.subresourceRange.baseArrayLayer = 0;
        view_create_info.subresourceRange.layerCount = 1;

        if (vkCreateImageView(static_cast<VkDevice>(RenderServer::getDevice()), &view_create_info, nullptr, reinterpret_cast<VkImageView*>(&image_views[i])) != VK_SUCCESS)
        {
            cout << "vkCreateImageView failed! aborting." << endl;
            exit(0);
        }
    }
}

#include <graphics.h>

#include <logger.h>
#include <Vulkan/vulkan.hpp>
#include <iostream>

using namespace PEngine;
using namespace std;

uint32_t PEngine::findMemoryType(const uint32_t type_bits, const uint32_t properties)
{
    VkPhysicalDeviceMemoryProperties memory_properties;
    vkGetPhysicalDeviceMemoryProperties(static_cast<VkPhysicalDevice>(RenderServer::getPhysicalDevice()), &memory_properties);

    for (uint32_t i = 0; i < memory_properties.memoryTypeCount; i++)
    {
        if ((type_bits & (1 << i)) && (memory_properties.memoryTypes[i].propertyFlags & properties) == properties)
        {
            return i;
        }
    }
    Logger::logMessage(Logger::MEDIUM_ERROR, "failed to find suitable memory type!");
    return 0;
}

Texture::Texture(glm::u32vec2 _extent, TextureType _type)
{
	extent = glm::max(_extent, glm::u32vec2(1, 1));
	type = _type;

    // create image
    VkImageCreateInfo image_create_info{ };
    image_create_info.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    image_create_info.imageType = VK_IMAGE_TYPE_2D;
    image_create_info.extent = { extent.x, extent.y, 1 };
    image_create_info.mipLevels = 1;
    image_create_info.arrayLayers = 1;
    image_create_info.tiling = VK_IMAGE_TILING_OPTIMAL;
    image_create_info.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    switch (type)
    {
    case TEXTURE_TYPE_SRGBA:
        image_create_info.format = VK_FORMAT_R8G8B8_SRGB;
        image_create_info.usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
        break;
    case TEXTURE_TYPE_DEPTH:
        image_create_info.format = static_cast<VkFormat>(Swapchain::getDepthImageFormat());
        image_create_info.usage = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
        break;
    case TEXTURE_TYPE_SWAPCHAIN:
        image_create_info.format = static_cast<VkFormat>(Swapchain::getSwapchainImageFormat());
        image_create_info.usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
        break;
    }
    image_create_info.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    image_create_info.samples = VK_SAMPLE_COUNT_1_BIT;
    if (vkCreateImage(static_cast<VkDevice>(RenderServer::getDevice()), &image_create_info, nullptr, reinterpret_cast<VkImage*>(&texture)) != VK_SUCCESS)
        Logger::logMessage(Logger::HEAVY_ERROR, "vkCreateImage failed!");
    layout = VK_IMAGE_LAYOUT_UNDEFINED;

    VkMemoryRequirements memory_requirements;
    vkGetImageMemoryRequirements(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkImage>(texture), &memory_requirements);

    VkMemoryAllocateInfo allocate_info{ };
    allocate_info.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocate_info.allocationSize = memory_requirements.size;
    allocate_info.memoryTypeIndex = findMemoryType(memory_requirements.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    if (vkAllocateMemory(static_cast<VkDevice>(RenderServer::getDevice()), &allocate_info, nullptr, reinterpret_cast<VkDeviceMemory*>(&memory)) != VK_SUCCESS)
        Logger::logMessage(Logger::HEAVY_ERROR, "vkAllocateMemory failed!");
    vkBindImageMemory(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkImage>(texture), static_cast<VkDeviceMemory>(memory), 0);

    // create image view
    VkImageViewCreateInfo view_create_info{ };
    view_create_info.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    view_create_info.image = static_cast<VkImage>(texture);
    view_create_info.viewType = VK_IMAGE_VIEW_TYPE_2D;
    view_create_info.format = image_create_info.format;
    if (type == TEXTURE_TYPE_DEPTH)
        view_create_info.subresourceRange.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
    else
        view_create_info.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    view_create_info.subresourceRange.baseMipLevel = 0;
    view_create_info.subresourceRange.levelCount = 1;
    view_create_info.subresourceRange.baseArrayLayer = 0;
    view_create_info.subresourceRange.layerCount = 1;

    if (vkCreateImageView(static_cast<VkDevice>(RenderServer::getDevice()), &view_create_info, nullptr, reinterpret_cast<VkImageView*>(&image_view)) != VK_SUCCESS)
        Logger::logMessage(Logger::MEDIUM_ERROR, "vkCreateImageView failed!");

    // create sampler
    VkSamplerCreateInfo create_info{ };
    create_info.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
    create_info.magFilter = VK_FILTER_LINEAR;
    create_info.minFilter = VK_FILTER_LINEAR;
    create_info.addressModeU = VK_SAMPLER_ADDRESS_MODE_REPEAT;
    create_info.addressModeV = VK_SAMPLER_ADDRESS_MODE_REPEAT;
    create_info.addressModeW = VK_SAMPLER_ADDRESS_MODE_REPEAT;
    VkPhysicalDeviceProperties properties{ };
    vkGetPhysicalDeviceProperties(static_cast<VkPhysicalDevice>(RenderServer::getPhysicalDevice()), &properties);
    create_info.anisotropyEnable = VK_TRUE;
    create_info.maxAnisotropy = properties.limits.maxSamplerAnisotropy;
    create_info.borderColor = VK_BORDER_COLOR_INT_OPAQUE_BLACK;
    create_info.unnormalizedCoordinates = VK_FALSE;
    create_info.compareEnable = VK_FALSE;
    create_info.compareOp = VK_COMPARE_OP_ALWAYS;
    create_info.mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR;
    create_info.mipLodBias = 0.0f;
    create_info.minLod = 0.0f;
    create_info.maxLod = 0.0f;
    if (vkCreateSampler(static_cast<VkDevice>(RenderServer::getDevice()), &create_info, nullptr, reinterpret_cast<VkSampler*>(&sampler)) != VK_SUCCESS)
        Logger::logMessage(Logger::MEDIUM_ERROR, "vkCreateSampler failed!");
}

Texture::~Texture()
{
    vkDestroySampler(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkSampler>(sampler), nullptr);
    vkDestroyImageView(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkImageView>(image_view), nullptr);
    vkDestroyImage(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkImage>(texture), nullptr);
    vkFreeMemory(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkDeviceMemory>(memory), nullptr);
}

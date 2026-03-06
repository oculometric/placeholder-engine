#include <graphics.h>

#include <filesystem.h>
#include <logger.h>
#include <Vulkan/vulkan.hpp>
#include <iostream>
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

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
    LOG_ERROR("failed to find suitable memory type!");
    return 0;
}

static GPUHandle beginTransientCommands()
{
    VkCommandBufferAllocateInfo allocate_info{ };
    allocate_info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocate_info.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocate_info.commandPool = static_cast<VkCommandPool>(RenderServer::getCommandPool());
    allocate_info.commandBufferCount = 1;

    VkCommandBuffer cmd_buf;
    vkAllocateCommandBuffers(static_cast<VkDevice>(RenderServer::getDevice()), &allocate_info, &cmd_buf);

    VkCommandBufferBeginInfo begin_info{ };
    begin_info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    begin_info.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

    vkBeginCommandBuffer(cmd_buf, &begin_info);

    return cmd_buf;
}

static void endTransientCommands(GPUHandle cmd_buf)
{
    vkEndCommandBuffer(static_cast<VkCommandBuffer>(cmd_buf));

    VkSubmitInfo submit_info{ };
    submit_info.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submit_info.commandBufferCount = 1;
    submit_info.pCommandBuffers = reinterpret_cast<VkCommandBuffer*>(&cmd_buf);
    vkQueueSubmit(static_cast<VkQueue>(RenderServer::getGraphicsQueue()), 1, &submit_info, VK_NULL_HANDLE);
    vkQueueWaitIdle(static_cast<VkQueue>(RenderServer::getGraphicsQueue()));
    vkFreeCommandBuffers(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkCommandPool>(RenderServer::getCommandPool()), 1, reinterpret_cast<VkCommandBuffer*>(&cmd_buf));
}

Texture::Texture(vector<glm::u8vec4> data, glm::u32vec2 _extent)
{
    extent = _extent;
    type = TextureType::TEXTURE_TYPE_SRGBA;

    createImage();
    transitionToLayout(VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);

    // create a staging buffer
    VkBufferCreateInfo buffer_create_info{ };
    buffer_create_info.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    buffer_create_info.size = sizeof(glm::u8vec4) * data.size();
    buffer_create_info.usage = VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
    buffer_create_info.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

    VkBuffer staging_buffer;
    if (vkCreateBuffer(static_cast<VkDevice>(RenderServer::getDevice()), &buffer_create_info, nullptr, &staging_buffer) != VK_SUCCESS)
        LOG_CRITICAL("vkCreateBuffer failed!");

    VkMemoryRequirements memory_requirements;
    vkGetBufferMemoryRequirements(static_cast<VkDevice>(RenderServer::getDevice()), staging_buffer, &memory_requirements);

    VkMemoryAllocateInfo allocate_info{ };
    allocate_info.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocate_info.allocationSize = memory_requirements.size;
    allocate_info.memoryTypeIndex = findMemoryType(memory_requirements.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

    VkDeviceMemory staging_buffer_memory;
    if (vkAllocateMemory(static_cast<VkDevice>(RenderServer::getDevice()), &allocate_info, nullptr, &staging_buffer_memory) != VK_SUCCESS)
        LOG_CRITICAL("vkAllocateMemory failed!");

    vkBindBufferMemory(static_cast<VkDevice>(RenderServer::getDevice()), staging_buffer, staging_buffer_memory, 0);

    void* staging_buffer_target;
    vkMapMemory(static_cast<VkDevice>(RenderServer::getDevice()), staging_buffer_memory, 0, sizeof(glm::u8vec4) * data.size(), 0, &staging_buffer_target);
    memcpy(staging_buffer_target, data.data(), data.size() * sizeof(glm::u8vec4));
    vkUnmapMemory(static_cast<VkDevice>(RenderServer::getDevice()), staging_buffer_memory);

    VkBufferImageCopy image_copy{ };
    image_copy.bufferOffset = 0;
    image_copy.bufferRowLength = 0;
    image_copy.bufferImageHeight = 0;

    image_copy.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    image_copy.imageSubresource.mipLevel = 0;
    image_copy.imageSubresource.baseArrayLayer = 0;
    image_copy.imageSubresource.layerCount = 1;

    image_copy.imageOffset = { 0, 0, 0 };
    image_copy.imageExtent = { extent.x, extent.y, 1 };

    VkCommandBuffer cmd_buf = static_cast<VkCommandBuffer>(beginTransientCommands());

    vkCmdCopyBufferToImage(cmd_buf, staging_buffer, static_cast<VkImage>(texture), static_cast<VkImageLayout>(layout), 1, &image_copy);

    endTransientCommands(cmd_buf);

    vkFreeMemory(static_cast<VkDevice>(RenderServer::getDevice()), staging_buffer_memory, nullptr);
    vkDestroyBuffer(static_cast<VkDevice>(RenderServer::getDevice()), staging_buffer, nullptr);

    transitionToLayout(VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
}

Texture::Texture(glm::u32vec2 _extent, TextureType _type)
{
	extent = glm::max(_extent, glm::u32vec2(1, 1));
	type = _type;

    createImage();
}

Texture::~Texture()
{
    vkDestroySampler(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkSampler>(sampler), nullptr);
    vkDestroyImageView(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkImageView>(image_view), nullptr);
    vkDestroyImage(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkImage>(texture), nullptr);
    vkFreeMemory(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkDeviceMemory>(memory), nullptr);
}

Texture* Texture::loadImage(string path)
{
    DataBlock data = Filesystem::load(path);
    if (data.size() < 2)
    {
        return nullptr;
    }

    int img_width;
    int img_height;
    int img_channels;
    stbi_uc* pixels = stbi_load_from_memory(data.data(), static_cast<int>(data.size()), &img_width, &img_height, &img_channels, STBI_rgb_alpha);

    glm::u32vec2 extent = { static_cast<uint32_t>(img_width), static_cast<uint32_t>(img_height) };
    vector<glm::u8vec4> image(extent.x * extent.y);
    for (uint32_t i = 0; i < extent.y; ++i)
    {
        uint32_t read_start = extent.x * (extent.y - (i + 1));
        uint32_t write_start = extent.x * i;
        for (uint32_t j = 0; j < extent.x; ++j)
        {
            stbi_uc red = pixels[(read_start * 4) + 0];
            stbi_uc green = pixels[(read_start * 4) + 1];
            stbi_uc blue = pixels[(read_start * 4) + 2];
            stbi_uc alpha = pixels[(read_start * 4) + 3];
            image[write_start] = glm::vec4{ red, green, blue, alpha };
            ++read_start;
            ++write_start;
        }
    }
    Texture* tex = new Texture(image, extent);

    stbi_image_free(pixels);

    return tex;
}

void Texture::transitionToLayout(uint32_t new_layout)
{
    VkImageMemoryBarrier memory_barrier{ };
    memory_barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    memory_barrier.oldLayout = static_cast<VkImageLayout>(layout);
    memory_barrier.newLayout = static_cast<VkImageLayout>(new_layout);
    memory_barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    memory_barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    memory_barrier.image = static_cast<VkImage>(texture);
    memory_barrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    memory_barrier.subresourceRange.baseMipLevel = 0;
    memory_barrier.subresourceRange.levelCount = 1;
    memory_barrier.subresourceRange.baseArrayLayer = 0;
    memory_barrier.subresourceRange.layerCount = 1;

    VkPipelineStageFlags dst_stage;
    VkPipelineStageFlags src_stage;
    if (layout == VK_IMAGE_LAYOUT_UNDEFINED && new_layout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL)
    {
        memory_barrier.srcAccessMask = 0;
        src_stage = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
        memory_barrier.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
        dst_stage = VK_PIPELINE_STAGE_TRANSFER_BIT;
    }
    else if (layout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL && new_layout == VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL)
    {
        memory_barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
        src_stage = VK_PIPELINE_STAGE_TRANSFER_BIT;
        memory_barrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;
        dst_stage = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
    }
    else
    {
        LOG_ERROR("unsupported layout transition!");
        return;
    }

    VkCommandBuffer cmd_buf = static_cast<VkCommandBuffer>(beginTransientCommands());

    vkCmdPipelineBarrier(cmd_buf, src_stage, dst_stage, 0, 0, nullptr, 0, nullptr, 1, &memory_barrier);

    endTransientCommands(cmd_buf);

    layout = new_layout;
}

void Texture::createImage()
{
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
        image_create_info.format = VK_FORMAT_R8G8B8A8_SRGB;
        image_create_info.usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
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
        LOG_CRITICAL("vkCreateImage failed!");
    layout = VK_IMAGE_LAYOUT_UNDEFINED;

    VkMemoryRequirements memory_requirements;
    vkGetImageMemoryRequirements(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkImage>(texture), &memory_requirements);

    VkMemoryAllocateInfo allocate_info{ };
    allocate_info.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocate_info.allocationSize = memory_requirements.size;
    allocate_info.memoryTypeIndex = findMemoryType(memory_requirements.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    if (vkAllocateMemory(static_cast<VkDevice>(RenderServer::getDevice()), &allocate_info, nullptr, reinterpret_cast<VkDeviceMemory*>(&memory)) != VK_SUCCESS)
        LOG_CRITICAL("vkAllocateMemory failed!");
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
        LOG_ERROR("vkCreateImageView failed!");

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
        LOG_ERROR("vkCreateSampler failed!");
}

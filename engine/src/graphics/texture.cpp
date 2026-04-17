#include <graphics.h>

#include <filesystem.h>
#include <logger.h>
#include <vulkan/vulkan.hpp>
#include <iostream>
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

using namespace PEngine;
using namespace std;

uint32_t PEngine::FindMemoryType(const uint32_t typeBits, const uint32_t properties)
{
    VkPhysicalDeviceMemoryProperties memoryProperties;
    vkGetPhysicalDeviceMemoryProperties(static_cast<VkPhysicalDevice>(RenderServer::GetPhysicalDevice()), &memoryProperties);

    for (uint32_t i = 0; i < memoryProperties.memoryTypeCount; i++)
    {
        if ((typeBits & (1 << i)) && (memoryProperties.memoryTypes[i].propertyFlags & properties) == properties)
        {
            return i;
        }
    }
    LOG_ERROR("failed to find suitable memory type!");
    return 0;
}

static GPUHandle BeginTransientCommands()
{
    VkCommandBufferAllocateInfo allocateInfo{ };
    allocateInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocateInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocateInfo.commandPool = static_cast<VkCommandPool>(RenderServer::GetCommandPool());
    allocateInfo.commandBufferCount = 1;

    VkCommandBuffer cmdBuf;
    vkAllocateCommandBuffers(static_cast<VkDevice>(RenderServer::GetDevice()), &allocateInfo, &cmdBuf);

    VkCommandBufferBeginInfo beginInfo{ };
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

    vkBeginCommandBuffer(cmdBuf, &beginInfo);

    return cmdBuf;
}

static void EndTransientCommands(GPUHandle cmdBuf)
{
    vkEndCommandBuffer(static_cast<VkCommandBuffer>(cmdBuf));

    VkSubmitInfo submitInfo{ };
    submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submitInfo.commandBufferCount = 1;
    submitInfo.pCommandBuffers = reinterpret_cast<VkCommandBuffer*>(&cmdBuf);
    vkQueueSubmit(static_cast<VkQueue>(RenderServer::GetGraphicsQueue()), 1, &submitInfo, VK_NULL_HANDLE);
    vkQueueWaitIdle(static_cast<VkQueue>(RenderServer::GetGraphicsQueue()));
    vkFreeCommandBuffers(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkCommandPool>(RenderServer::GetCommandPool()), 1, reinterpret_cast<VkCommandBuffer*>(&cmdBuf));
}

Texture::Texture(vector<glm::u8vec4> data, glm::u32vec2 extent)
{
    m_extent = extent;
    m_type = TextureType::TEXTURE_TYPE_SRGBA;

    CreateImage();
    TransitionToLayout(VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);

    // create a staging buffer
    VkBufferCreateInfo bufferCreateInfo{ };
    bufferCreateInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    bufferCreateInfo.size = sizeof(glm::u8vec4) * data.size();
    bufferCreateInfo.usage = VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
    bufferCreateInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

    VkBuffer stagingBuffer;
    if (vkCreateBuffer(static_cast<VkDevice>(RenderServer::GetDevice()), &bufferCreateInfo, nullptr, &stagingBuffer) != VK_SUCCESS)
        LOG_CRITICAL("vkCreateBuffer failed!");

    VkMemoryRequirements memoryRequirements;
    vkGetBufferMemoryRequirements(static_cast<VkDevice>(RenderServer::GetDevice()), stagingBuffer, &memoryRequirements);

    VkMemoryAllocateInfo allocateInfo{ };
    allocateInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocateInfo.allocationSize = memoryRequirements.size;
    allocateInfo.memoryTypeIndex = FindMemoryType(memoryRequirements.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

    VkDeviceMemory stagingBufferMemory;
    if (vkAllocateMemory(static_cast<VkDevice>(RenderServer::GetDevice()), &allocateInfo, nullptr, &stagingBufferMemory) != VK_SUCCESS)
        LOG_CRITICAL("vkAllocateMemory failed!");

    vkBindBufferMemory(static_cast<VkDevice>(RenderServer::GetDevice()), stagingBuffer, stagingBufferMemory, 0);

    void* stagingBufferTarget;
    vkMapMemory(static_cast<VkDevice>(RenderServer::GetDevice()), stagingBufferMemory, 0, sizeof(glm::u8vec4) * data.size(), 0, &stagingBufferTarget);
    memcpy(stagingBufferTarget, data.data(), data.size() * sizeof(glm::u8vec4));
    vkUnmapMemory(static_cast<VkDevice>(RenderServer::GetDevice()), stagingBufferMemory);

    VkBufferImageCopy imageCopy{ };
    imageCopy.bufferOffset = 0;
    imageCopy.bufferRowLength = 0;
    imageCopy.bufferImageHeight = 0;

    imageCopy.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    imageCopy.imageSubresource.mipLevel = 0;
    imageCopy.imageSubresource.baseArrayLayer = 0;
    imageCopy.imageSubresource.layerCount = 1;

    imageCopy.imageOffset = { 0, 0, 0 };
    imageCopy.imageExtent = { m_extent.x, m_extent.y, 1 };

    VkCommandBuffer cmdBuf = static_cast<VkCommandBuffer>(BeginTransientCommands());

    vkCmdCopyBufferToImage(cmdBuf, stagingBuffer, static_cast<VkImage>(m_texture), static_cast<VkImageLayout>(m_layout), 1, &imageCopy);

    EndTransientCommands(cmdBuf);

    vkFreeMemory(static_cast<VkDevice>(RenderServer::GetDevice()), stagingBufferMemory, nullptr);
    vkDestroyBuffer(static_cast<VkDevice>(RenderServer::GetDevice()), stagingBuffer, nullptr);

    TransitionToLayout(VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
}

Texture::Texture(glm::u32vec2 extent, TextureType type)
{
	m_extent = glm::max(extent, glm::u32vec2(1, 1));
	m_type = type;

    CreateImage();
}

Texture::~Texture()
{
    RenderServer::WaitIdle();
    vkDestroySampler(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkSampler>(m_sampler), nullptr);
    vkDestroyImageView(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkImageView>(m_imageView), nullptr);
    vkDestroyImage(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkImage>(m_texture), nullptr);
    vkFreeMemory(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkDeviceMemory>(m_memory), nullptr);
}

std::shared_ptr<Texture> Texture::LoadImage(string path)
{
    DataBlock data = Filesystem::Load(path);
    if (data.size() < 2)
    {
        LOG_WARNING("Texture: " + path + " could not be loaded! Using fallback.");
        data = Filesystem::Load("res://textures/MissingTexture.png");
        if (data.size() < 2)
        {
            LOG_CRITICAL("Fallback texture res://textures/MissingTexture.png could not be loaded! Aborting.");
        }
    }

    int imgWidth;
    int imgHeight;
    int imgChannels;
    stbi_uc* pixels = stbi_load_from_memory(data.data(), static_cast<int>(data.size()), &imgWidth, &imgHeight, &imgChannels, STBI_rgb_alpha);

    glm::u32vec2 extent = { static_cast<uint32_t>(imgWidth), static_cast<uint32_t>(imgHeight) };
    vector<glm::u8vec4> image(extent.x * extent.y);
    for (uint32_t i = 0; i < extent.y; ++i)
    {
        uint32_t readStart = extent.x * (extent.y - (i + 1));
        uint32_t writeStart = extent.x * i;
        for (uint32_t j = 0; j < extent.x; ++j)
        {
            stbi_uc red = pixels[(readStart * 4) + 0];
            stbi_uc green = pixels[(readStart * 4) + 1];
            stbi_uc blue = pixels[(readStart * 4) + 2];
            stbi_uc alpha = pixels[(readStart * 4) + 3];
            image[writeStart] = glm::vec4{ red, green, blue, alpha };
            ++readStart;
            ++writeStart;
        }
    }
    shared_ptr<Texture> tex = make_shared<Texture>(image, extent);

    stbi_image_free(pixels);

    return tex;
}

void Texture::SetFiltering(bool linear)
{
    if (linear == filter_linear)
        return;
    RenderServer::WaitIdle();
    vkDestroySampler(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkSampler>(m_sampler), nullptr);
    filter_linear = linear;
    CreateSampler();
}

void Texture::SetRepeat(bool repeat)
{
    if (repeat == address_repeat)
        return;
    RenderServer::WaitIdle();
    vkDestroySampler(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkSampler>(m_sampler), nullptr);
    address_repeat = repeat;
    CreateSampler();
}

void Texture::TransitionToLayout(uint32_t newLayout)
{
    VkImageMemoryBarrier memoryBarrier{ };
    memoryBarrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    memoryBarrier.oldLayout = static_cast<VkImageLayout>(m_layout);
    memoryBarrier.newLayout = static_cast<VkImageLayout>(newLayout);
    memoryBarrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    memoryBarrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    memoryBarrier.image = static_cast<VkImage>(m_texture);
    memoryBarrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    memoryBarrier.subresourceRange.baseMipLevel = 0;
    memoryBarrier.subresourceRange.levelCount = 1;
    memoryBarrier.subresourceRange.baseArrayLayer = 0;
    memoryBarrier.subresourceRange.layerCount = 1;

    VkPipelineStageFlags dstStage;
    VkPipelineStageFlags srcStage;
    if (m_layout == VK_IMAGE_LAYOUT_UNDEFINED && newLayout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL)
    {
        memoryBarrier.srcAccessMask = 0;
        srcStage = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
        memoryBarrier.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
        dstStage = VK_PIPELINE_STAGE_TRANSFER_BIT;
    }
    else if (m_layout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL && newLayout == VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL)
    {
        memoryBarrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
        srcStage = VK_PIPELINE_STAGE_TRANSFER_BIT;
        memoryBarrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;
        dstStage = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
    }
    else
    {
        LOG_ERROR("unsupported layout transition!");
        return;
    }

    VkCommandBuffer cmdBuf = static_cast<VkCommandBuffer>(BeginTransientCommands());

    vkCmdPipelineBarrier(cmdBuf, srcStage, dstStage, 0, 0, nullptr, 0, nullptr, 1, &memoryBarrier);

    EndTransientCommands(cmdBuf);

    m_layout = newLayout;
}

void Texture::Clear(GPUHandle commandBuffer, glm::vec4 clearValue)
{
    VkImageSubresourceRange range;
    range.baseArrayLayer = 0;
    range.layerCount = 1;
    range.baseMipLevel = 0;
    range.levelCount = 1;
    if (m_type == TEXTURE_TYPE_DEPTH)
    {
        VkClearDepthStencilValue clearDepthValue;
        clearDepthValue.depth = 1.0f;
        range.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
        vkCmdClearDepthStencilImage(static_cast<VkCommandBuffer>(commandBuffer),
                                    static_cast<VkImage>(m_texture),
                                    static_cast<VkImageLayout>(m_layout),
                                    &clearDepthValue, 
                                    1, &range);
    }
    else
    {
        VkClearColorValue clearColorValue;
        clearColorValue.float32[0] = clearValue.r;
        clearColorValue.float32[1] = clearValue.g;
        clearColorValue.float32[2] = clearValue.b;
        clearColorValue.float32[3] = clearValue.a;
        range.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        vkCmdClearColorImage(static_cast<VkCommandBuffer>(commandBuffer), 
                            static_cast<VkImage>(m_texture), 
                            static_cast<VkImageLayout>(m_layout), 
                            &clearColorValue,
                            1, &range);
    }
}

void Texture::CreateImage()
{
    // create image
    VkImageCreateInfo imageCreateInfo{ };
    imageCreateInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    imageCreateInfo.imageType = VK_IMAGE_TYPE_2D;
    imageCreateInfo.extent = { m_extent.x, m_extent.y, 1 };
    imageCreateInfo.mipLevels = 1;
    imageCreateInfo.arrayLayers = 1;
    imageCreateInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
    imageCreateInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    switch (m_type)
    {
    case TEXTURE_TYPE_SRGBA:
        imageCreateInfo.format = VK_FORMAT_R8G8B8A8_SRGB;
        imageCreateInfo.usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
        break;
    case TEXTURE_TYPE_DEPTH:
        imageCreateInfo.format = static_cast<VkFormat>(Swapchain::GetDepthImageFormat());
        imageCreateInfo.usage = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
        break;
    case TEXTURE_TYPE_SWAPCHAIN:
        imageCreateInfo.format = static_cast<VkFormat>(Swapchain::GetSwapchainImageFormat());
        imageCreateInfo.usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
        break;
    }
    imageCreateInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    imageCreateInfo.samples = VK_SAMPLE_COUNT_1_BIT;
    if (vkCreateImage(static_cast<VkDevice>(RenderServer::GetDevice()), &imageCreateInfo, nullptr, reinterpret_cast<VkImage*>(&m_texture)) != VK_SUCCESS)
        LOG_CRITICAL("vkCreateImage failed!");
    m_layout = VK_IMAGE_LAYOUT_UNDEFINED;

    VkMemoryRequirements memoryRequirements;
    vkGetImageMemoryRequirements(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkImage>(m_texture), &memoryRequirements);

    VkMemoryAllocateInfo allocateInfo{ };
    allocateInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocateInfo.allocationSize = memoryRequirements.size;
    allocateInfo.memoryTypeIndex = FindMemoryType(memoryRequirements.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    if (vkAllocateMemory(static_cast<VkDevice>(RenderServer::GetDevice()), &allocateInfo, nullptr, reinterpret_cast<VkDeviceMemory*>(&m_memory)) != VK_SUCCESS)
        LOG_CRITICAL("vkAllocateMemory failed!");
    vkBindImageMemory(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkImage>(m_texture), static_cast<VkDeviceMemory>(m_memory), 0);

    // create image view
    VkImageViewCreateInfo viewCreateInfo{ };
    viewCreateInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    viewCreateInfo.image = static_cast<VkImage>(m_texture);
    viewCreateInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
    viewCreateInfo.format = imageCreateInfo.format;
    if (m_type == TEXTURE_TYPE_DEPTH)
        viewCreateInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
    else
        viewCreateInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    viewCreateInfo.subresourceRange.baseMipLevel = 0;
    viewCreateInfo.subresourceRange.levelCount = 1;
    viewCreateInfo.subresourceRange.baseArrayLayer = 0;
    viewCreateInfo.subresourceRange.layerCount = 1;

    if (vkCreateImageView(static_cast<VkDevice>(RenderServer::GetDevice()), &viewCreateInfo, nullptr, reinterpret_cast<VkImageView*>(&m_imageView)) != VK_SUCCESS)
        LOG_ERROR("vkCreateImageView failed!");

    // create sampler
    CreateSampler();
}

void Texture::CreateSampler()
{
    VkSamplerCreateInfo createInfo{ };
    createInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
    createInfo.magFilter = filter_linear ? VK_FILTER_LINEAR : VK_FILTER_NEAREST;
    createInfo.minFilter = createInfo.magFilter;
    createInfo.addressModeU = address_repeat ? VK_SAMPLER_ADDRESS_MODE_REPEAT : VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    createInfo.addressModeV = createInfo.addressModeU;
    createInfo.addressModeW = createInfo.addressModeU;
    VkPhysicalDeviceProperties properties{ };
    vkGetPhysicalDeviceProperties(static_cast<VkPhysicalDevice>(RenderServer::GetPhysicalDevice()), &properties);
    createInfo.anisotropyEnable = VK_TRUE;
    createInfo.maxAnisotropy = properties.limits.maxSamplerAnisotropy;
    createInfo.borderColor = VK_BORDER_COLOR_INT_OPAQUE_BLACK;
    createInfo.unnormalizedCoordinates = VK_FALSE;
    createInfo.compareEnable = VK_FALSE;
    createInfo.compareOp = VK_COMPARE_OP_ALWAYS;
    createInfo.mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR;
    createInfo.mipLodBias = 0.0f;
    createInfo.minLod = 0.0f;
    createInfo.maxLod = 0.0f;
    if (vkCreateSampler(static_cast<VkDevice>(RenderServer::GetDevice()), &createInfo, nullptr, reinterpret_cast<VkSampler*>(&m_sampler)) != VK_SUCCESS)
        LOG_ERROR("vkCreateSampler failed!");
}
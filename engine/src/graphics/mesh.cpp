#include <graphics.h>

#include <Vulkan/vulkan.hpp>
#include <iostream>

using namespace PEngine;
using namespace std;

Mesh::Mesh(vector<Vertex> vertices, vector<uint16_t> indices)
{
    index_count = static_cast<uint32_t>(indices.size());

    // vertex buffer
    VkBufferCreateInfo buffer_create_info{ };
    buffer_create_info.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    buffer_create_info.size = sizeof(Vertex) * vertices.size();
    buffer_create_info.usage = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT;
    buffer_create_info.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

    if (vkCreateBuffer(static_cast<VkDevice>(RenderServer::getDevice()), &buffer_create_info, nullptr, reinterpret_cast<VkBuffer*>(&vertex_buffer)) != VK_SUCCESS)
    {
        cout << "vkCreateBuffer failed! aborting." << endl;
        exit(0);
    }

    VkMemoryRequirements memory_requirements;
    vkGetBufferMemoryRequirements(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkBuffer>(vertex_buffer), &memory_requirements);

    VkMemoryAllocateInfo allocate_info{ };
    allocate_info.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocate_info.allocationSize = memory_requirements.size;
    allocate_info.memoryTypeIndex = findMemoryType(memory_requirements.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

    if (vkAllocateMemory(static_cast<VkDevice>(RenderServer::getDevice()), &allocate_info, nullptr, reinterpret_cast<VkDeviceMemory*>(&vertex_buffer_memory)) != VK_SUCCESS)
    {
        cout << "vkAllocateMemory failed! aborting." << endl;
        exit(0);
    }

    vkBindBufferMemory(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkBuffer>(vertex_buffer), static_cast<VkDeviceMemory>(vertex_buffer_memory), 0);

    // index buffer
    buffer_create_info.size = sizeof(uint16_t) * indices.size();
    buffer_create_info.usage = VK_BUFFER_USAGE_INDEX_BUFFER_BIT;

    if (vkCreateBuffer(static_cast<VkDevice>(RenderServer::getDevice()), &buffer_create_info, nullptr, reinterpret_cast<VkBuffer*>(&index_buffer)) != VK_SUCCESS)
    {
        cout << "vkCreateBuffer failed! aborting." << endl;
        exit(0);
    }
    vkGetBufferMemoryRequirements(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkBuffer>(index_buffer), &memory_requirements);

    allocate_info.allocationSize = memory_requirements.size;
    allocate_info.memoryTypeIndex = findMemoryType(memory_requirements.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

    if (vkAllocateMemory(static_cast<VkDevice>(RenderServer::getDevice()), &allocate_info, nullptr, reinterpret_cast<VkDeviceMemory*>(&index_buffer_memory)) != VK_SUCCESS)
    {
        cout << "vkAllocateMemory failed! aborting." << endl;
        exit(0);
    }

    vkBindBufferMemory(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkBuffer>(index_buffer), static_cast<VkDeviceMemory>(index_buffer_memory), 0);


    // load up the data
    void* mapped_memory = nullptr;
    vkMapMemory(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkDeviceMemory>(vertex_buffer_memory), 0, sizeof(Vertex) * vertices.size(), 0, &mapped_memory);
    memcpy(mapped_memory, vertices.data(), sizeof(Vertex) * vertices.size());
    vkUnmapMemory(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkDeviceMemory>(vertex_buffer_memory));

    vkMapMemory(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkDeviceMemory>(index_buffer_memory), 0, sizeof(uint16_t) * indices.size(), 0, &mapped_memory);
    memcpy(mapped_memory, indices.data(), sizeof(uint16_t) * indices.size());
    vkUnmapMemory(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkDeviceMemory>(index_buffer_memory));
}

Mesh::~Mesh()
{
    vkDestroyBuffer(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkBuffer>(vertex_buffer), nullptr);
    vkFreeMemory(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkDeviceMemory>(vertex_buffer_memory), nullptr);
    
    vkDestroyBuffer(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkBuffer>(index_buffer), nullptr);
    vkFreeMemory(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkDeviceMemory>(index_buffer_memory), nullptr);
}

void Mesh::draw(GPUHandle command_buffer, uint32_t frame_index) const
{
    const VkBuffer vertex_buffers[] = { static_cast<VkBuffer>(vertex_buffer) };
    constexpr VkDeviceSize offsets[] = { 0 };
    vkCmdBindVertexBuffers(static_cast<VkCommandBuffer>(command_buffer), 0, 1, vertex_buffers, offsets);
    vkCmdBindIndexBuffer(static_cast<VkCommandBuffer>(command_buffer), static_cast<VkBuffer>(index_buffer), 0, VK_INDEX_TYPE_UINT16);
    vkCmdDrawIndexed(static_cast<VkCommandBuffer>(command_buffer), index_count, 1, 0, 0, 0);
}

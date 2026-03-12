#include <graphics.h>

#include <logger.h>
#include <vulkan/vulkan.hpp>
#include <iostream>

using namespace PEngine;
using namespace std;

Mesh::Mesh(vector<Vertex> vertices, vector<uint16_t> indices)
{
    m_indexCount = static_cast<uint32_t>(indices.size());

    // vertex buffer
    VkBufferCreateInfo bufferCreateInfo{ };
    bufferCreateInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    bufferCreateInfo.size = sizeof(Vertex) * vertices.size();
    bufferCreateInfo.usage = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT;
    bufferCreateInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

    if (vkCreateBuffer(static_cast<VkDevice>(RenderServer::GetDevice()), &bufferCreateInfo, nullptr, reinterpret_cast<VkBuffer*>(&m_vertexBuffer)) != VK_SUCCESS)
        LOG_CRITICAL("vkCreateBuffer failed!");

    VkMemoryRequirements memoryRequirements;
    vkGetBufferMemoryRequirements(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkBuffer>(m_vertexBuffer), &memoryRequirements);

    VkMemoryAllocateInfo allocateInfo{ };
    allocateInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocateInfo.allocationSize = memoryRequirements.size;
    allocateInfo.memoryTypeIndex = FindMemoryType(memoryRequirements.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

    if (vkAllocateMemory(static_cast<VkDevice>(RenderServer::GetDevice()), &allocateInfo, nullptr, reinterpret_cast<VkDeviceMemory*>(&m_vertexBufferMemory)) != VK_SUCCESS)
        LOG_CRITICAL("vkAllocateMemory failed!");

    vkBindBufferMemory(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkBuffer>(m_vertexBuffer), static_cast<VkDeviceMemory>(m_vertexBufferMemory), 0);

    // index buffer
    bufferCreateInfo.size = sizeof(uint16_t) * indices.size();
    bufferCreateInfo.usage = VK_BUFFER_USAGE_INDEX_BUFFER_BIT;

    if (vkCreateBuffer(static_cast<VkDevice>(RenderServer::GetDevice()), &bufferCreateInfo, nullptr, reinterpret_cast<VkBuffer*>(&m_indexBuffer)) != VK_SUCCESS)
        LOG_CRITICAL("vkCreateBuffer failed!");
    vkGetBufferMemoryRequirements(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkBuffer>(m_indexBuffer), &memoryRequirements);

    allocateInfo.allocationSize = memoryRequirements.size;
    allocateInfo.memoryTypeIndex = FindMemoryType(memoryRequirements.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

    if (vkAllocateMemory(static_cast<VkDevice>(RenderServer::GetDevice()), &allocateInfo, nullptr, reinterpret_cast<VkDeviceMemory*>(&m_indexBufferMemory)) != VK_SUCCESS)
        LOG_CRITICAL("vkAllocateMemory failed!");

    vkBindBufferMemory(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkBuffer>(m_indexBuffer), static_cast<VkDeviceMemory>(m_indexBufferMemory), 0);


    // load up the data
    void* mappedMemory = nullptr;
    vkMapMemory(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkDeviceMemory>(m_vertexBufferMemory), 0, sizeof(Vertex) * vertices.size(), 0, &mappedMemory);
    memcpy(mappedMemory, vertices.data(), sizeof(Vertex) * vertices.size());
    vkUnmapMemory(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkDeviceMemory>(m_vertexBufferMemory));

    vkMapMemory(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkDeviceMemory>(m_indexBufferMemory), 0, sizeof(uint16_t) * indices.size(), 0, &mappedMemory);
    memcpy(mappedMemory, indices.data(), sizeof(uint16_t) * indices.size());
    vkUnmapMemory(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkDeviceMemory>(m_indexBufferMemory));
}

Mesh::~Mesh()
{
    RenderServer::WaitIdle();
    vkDestroyBuffer(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkBuffer>(m_vertexBuffer), nullptr);
    vkFreeMemory(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkDeviceMemory>(m_vertexBufferMemory), nullptr);
    
    vkDestroyBuffer(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkBuffer>(m_indexBuffer), nullptr);
    vkFreeMemory(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkDeviceMemory>(m_indexBufferMemory), nullptr);
}

void Mesh::Draw(GPUHandle commandBuffer, uint32_t frameIndex) const
{
    const VkBuffer vertexBuffers[] = { static_cast<VkBuffer>(m_vertexBuffer) };
    constexpr VkDeviceSize offsets[] = { 0 };
    vkCmdBindVertexBuffers(static_cast<VkCommandBuffer>(commandBuffer), 0, 1, vertexBuffers, offsets);
    vkCmdBindIndexBuffer(static_cast<VkCommandBuffer>(commandBuffer), static_cast<VkBuffer>(m_indexBuffer), 0, VK_INDEX_TYPE_UINT16);
    vkCmdDrawIndexed(static_cast<VkCommandBuffer>(commandBuffer), m_indexCount, 1, 0, 0, 0);
}

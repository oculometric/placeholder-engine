#include <graphics.h>

#include <Vulkan/vulkan.hpp>
#include <iostream>

using namespace PEngine;
using namespace std;

UniformBuffer::UniformBuffer(uint32_t descriptor_set_index, GPUHandle descriptor_set_layout, size_t uniform_buffer_size)
{
	set_index = descriptor_set_index;

	live_uniform_buffer.resize(uniform_buffer_size);
	buffers.resize(RenderServer::getFramesInFlight());
	for (auto& [uniform_buffer, memory] : buffers)
	{
        VkBufferCreateInfo buffer_create_info{ };
        buffer_create_info.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
        buffer_create_info.size = uniform_buffer_size;
        buffer_create_info.usage = VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT;
        buffer_create_info.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

        if (vkCreateBuffer(static_cast<VkDevice>(RenderServer::getDevice()), &buffer_create_info, nullptr, reinterpret_cast<VkBuffer*>(&uniform_buffer)) != VK_SUCCESS)
        {
            cout << "vkCreateBuffer failed! aborting." << endl;
            exit(0);
        }

        // then we need to find appropriate memory
        VkMemoryRequirements memory_requirements;
        vkGetBufferMemoryRequirements(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkBuffer>(uniform_buffer), &memory_requirements);

        // and allocate it
        VkMemoryAllocateInfo allocate_info{ };
        allocate_info.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        allocate_info.allocationSize = memory_requirements.size;
        allocate_info.memoryTypeIndex = findMemoryType(memory_requirements.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

        if (vkAllocateMemory(static_cast<VkDevice>(RenderServer::getDevice()), &allocate_info, nullptr, reinterpret_cast<VkDeviceMemory*>(&memory)) != VK_SUCCESS)
        {
            cout << "vkAllocateMemory failed! aborting." << endl;
            exit(0);
        }

        // and bind it to our buffer
        vkBindBufferMemory(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkBuffer>(uniform_buffer), static_cast<VkDeviceMemory>(memory), 0);
	}

	const vector<VkDescriptorSetLayout> set_layouts(buffers.size(), static_cast<VkDescriptorSetLayout>(descriptor_set_layout));
	VkDescriptorSetAllocateInfo descriptor_set_alloc_info{ };
	descriptor_set_alloc_info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
	descriptor_set_alloc_info.descriptorPool = static_cast<VkDescriptorPool>(RenderServer::getDescriptorPool());
	descriptor_set_alloc_info.descriptorSetCount = static_cast<uint32_t>(buffers.size());
	descriptor_set_alloc_info.pSetLayouts = set_layouts.data();
	descriptor_sets.resize(buffers.size());
    if (vkAllocateDescriptorSets(static_cast<VkDevice>(RenderServer::getDevice()), &descriptor_set_alloc_info, reinterpret_cast<VkDescriptorSet*>(descriptor_sets.data())) != VK_SUCCESS)
    {
        cout << "vkAllocateDescriptorSets failed! aborting." << endl;
        exit(0);
    }

    for (size_t i = 0; i < descriptor_sets.size(); ++i)
    {
        VkWriteDescriptorSet descriptor_write{ };
        descriptor_write.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        descriptor_write.dstSet = static_cast<VkDescriptorSet>(descriptor_sets[i]);
        descriptor_write.dstBinding = 0;
        descriptor_write.dstArrayElement = 0;
        descriptor_write.descriptorCount = 1;

        VkDescriptorBufferInfo buffer_info{ };
        VkDescriptorImageInfo image_info{ };
        buffer_info.buffer = static_cast<VkBuffer>(buffers[i].first);
        buffer_info.offset = 0;
        buffer_info.range = static_cast<VkDeviceSize>(live_uniform_buffer.size());
        descriptor_write.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
        descriptor_write.pBufferInfo = &buffer_info;
        vkUpdateDescriptorSets(static_cast<VkDevice>(RenderServer::getDevice()), 1, &descriptor_write, 0, nullptr);
    }
}

UniformBuffer::~UniformBuffer()
{
    vkFreeDescriptorSets(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkDescriptorPool>(RenderServer::getDescriptorPool()), static_cast<uint32_t>(descriptor_sets.size()), reinterpret_cast<VkDescriptorSet*>(descriptor_sets.data()));
    descriptor_sets.clear();
    for (auto& [buffer, memory] : buffers)
    {
        vkDestroyBuffer(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkBuffer>(buffer), nullptr);
        vkFreeMemory(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkDeviceMemory>(memory), nullptr);
    }
    buffers.clear();
    live_uniform_buffer.clear();
}

void UniformBuffer::setTexture(uint32_t binding, const Texture* texture)
{
    for (size_t i = 0; i < descriptor_sets.size(); ++i)
    {
        VkWriteDescriptorSet descriptor_write{ };
        descriptor_write.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        descriptor_write.dstSet = static_cast<VkDescriptorSet>(descriptor_sets[i]);
        descriptor_write.dstBinding = binding;
        descriptor_write.dstArrayElement = 0;
        descriptor_write.descriptorCount = 1;

        VkDescriptorBufferInfo buffer_info{ };
        VkDescriptorImageInfo image_info{ };
        image_info.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        image_info.imageView = static_cast<VkImageView>(texture->getView());
        image_info.sampler = static_cast<VkSampler>(texture->getSampler());
        descriptor_write.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        descriptor_write.pImageInfo = &image_info;
        vkUpdateDescriptorSets(static_cast<VkDevice>(RenderServer::getDevice()), 1, &descriptor_write, 0, nullptr);
    }
}

void UniformBuffer::bind(GPUHandle command_buffer, uint32_t frame_index) const
{
    void* mapped_memory = nullptr;
    vkMapMemory(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkDeviceMemory>(buffers[frame_index].second), 0, live_uniform_buffer.size(), 0, &mapped_memory);
    memcpy(mapped_memory, live_uniform_buffer.data(), live_uniform_buffer.size());
    vkUnmapMemory(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkDeviceMemory>(buffers[frame_index].second));
    VkDescriptorSet binding_set = static_cast<VkDescriptorSet>(descriptor_sets[frame_index]);
    vkCmdBindDescriptorSets(static_cast<VkCommandBuffer>(command_buffer), VK_PIPELINE_BIND_POINT_GRAPHICS, static_cast<VkPipelineLayout>(RenderServer::getPipelineLayout()), set_index, 1, &binding_set, 0, nullptr);
}

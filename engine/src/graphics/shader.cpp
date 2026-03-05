#include <graphics.h>

#include <filesystem.h>
#include <logger.h>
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
            Logger::logMessage(Logger::HEAVY_ERROR, "vkCreateBuffer failed!");

        // then we need to find appropriate memory
        VkMemoryRequirements memory_requirements;
        vkGetBufferMemoryRequirements(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkBuffer>(uniform_buffer), &memory_requirements);

        // and allocate it
        VkMemoryAllocateInfo allocate_info{ };
        allocate_info.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        allocate_info.allocationSize = memory_requirements.size;
        allocate_info.memoryTypeIndex = findMemoryType(memory_requirements.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

        if (vkAllocateMemory(static_cast<VkDevice>(RenderServer::getDevice()), &allocate_info, nullptr, reinterpret_cast<VkDeviceMemory*>(&memory)) != VK_SUCCESS)
            Logger::logMessage(Logger::HEAVY_ERROR, "vkAllocateMemory failed!");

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
        Logger::logMessage(Logger::HEAVY_ERROR, "vkAllocateDescriptorSets failed!");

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

Shader::Shader(string compiled_path_base, size_t uniform_buffer_size, size_t texture_bindings)
{
    uniform_size = uniform_buffer_size;

    vector<uint8_t> vert_blob = Filesystem::readFile(compiled_path_base + ".vert.spv");
    vector<uint8_t> frag_blob = Filesystem::readFile(compiled_path_base + ".frag.spv");

    if (vert_blob.empty() || frag_blob.empty())
    {
        Logger::logMessage(Logger::MEDIUM_ERROR, "unable to load shader!");
        return;
    }

    // create shader modules
    VkShaderModuleCreateInfo create_info{ };
    create_info.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
    create_info.codeSize = vert_blob.size();
    create_info.pCode = reinterpret_cast<uint32_t*>(vert_blob.data());
    if (vkCreateShaderModule(static_cast<VkDevice>(RenderServer::getDevice()), &create_info, nullptr, reinterpret_cast<VkShaderModule*>(&vert_module)) != VK_SUCCESS)
    {
        Logger::logMessage(Logger::MEDIUM_ERROR, "vkCreateShaderModule failed!");
        return;
    }

    create_info.codeSize = frag_blob.size();
    create_info.pCode = reinterpret_cast<uint32_t*>(frag_blob.data());
    if (vkCreateShaderModule(static_cast<VkDevice>(RenderServer::getDevice()), &create_info, nullptr, reinterpret_cast<VkShaderModule*>(&frag_module)) != VK_SUCCESS)
    {
        Logger::logMessage(Logger::MEDIUM_ERROR, "vkCreateShaderModule failed!");
        return;
    }

    // create descriptor set layout
    vector<VkDescriptorSetLayoutBinding> layout_bindings;
    VkDescriptorSetLayoutBinding layout_binding{ };
    layout_binding.binding = 0;
    layout_binding.descriptorType =  VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    layout_binding.descriptorCount = 1;
    layout_binding.pImmutableSamplers = nullptr;
    layout_binding.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
    layout_bindings.push_back(layout_binding);

    for (size_t i = 0; i < texture_bindings; ++i)
    {
        layout_binding.binding = static_cast<uint32_t>(i + 1);
        layout_binding.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        layout_binding.descriptorCount = 1;
        layout_binding.pImmutableSamplers = nullptr;
        layout_binding.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
        layout_bindings.push_back(layout_binding);
    }

    VkDescriptorSetLayoutCreateInfo set_layout_create_info{ };
    set_layout_create_info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    set_layout_create_info.bindingCount = static_cast<uint32_t>(layout_bindings.size());
    set_layout_create_info.pBindings = layout_bindings.data();

    if (vkCreateDescriptorSetLayout(static_cast<VkDevice>(RenderServer::getDevice()), &set_layout_create_info, nullptr, reinterpret_cast<VkDescriptorSetLayout*>(&descriptor_set_layout)) != VK_SUCCESS)
    {
        Logger::logMessage(Logger::MEDIUM_ERROR, "vkCreateDescriptorSetLayout failed!");
        return;
    }

    VkPipelineLayoutCreateInfo layout_create_info{ };
    layout_create_info.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    layout_create_info.setLayoutCount = 3;
    const VkDescriptorSetLayout layouts[3] =
    {
        static_cast<VkDescriptorSetLayout>(RenderServer::getSceneDescriptorSetLayout()),
        static_cast<VkDescriptorSetLayout>(RenderServer::getObjectDescriptorSetLayout()),
        static_cast<VkDescriptorSetLayout>(descriptor_set_layout)
    };
    layout_create_info.pSetLayouts = layouts;

    if (vkCreatePipelineLayout(static_cast<VkDevice>(RenderServer::getDevice()), &layout_create_info, nullptr, reinterpret_cast<VkPipelineLayout*>(&pipeline_layout)) != VK_SUCCESS)
    {
        Logger::logMessage(Logger::MEDIUM_ERROR, "vkCreatePipelineLayout failed!");
        return;
    }
}

Shader::~Shader()
{
    vkDestroyPipelineLayout(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkPipelineLayout>(pipeline_layout), nullptr);
    vkDestroyDescriptorSetLayout(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkDescriptorSetLayout>(descriptor_set_layout), nullptr);

    vkDestroyShaderModule(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkShaderModule>(vert_module), nullptr);
    vkDestroyShaderModule(static_cast<VkDevice>(RenderServer::getDevice()), static_cast<VkShaderModule>(frag_module), nullptr);
}

GPUHandle Shader::createPipeline(bool backface_cull, bool draw_wireframe, bool depth_write_enable, bool depth_test_enable)
{
    array<VkDynamicState, 2> dynamic_states =
    {
        VK_DYNAMIC_STATE_VIEWPORT,
        VK_DYNAMIC_STATE_SCISSOR
    };

    VkPipelineDynamicStateCreateInfo dynamic_state_create_info{ };
    dynamic_state_create_info.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
    dynamic_state_create_info.dynamicStateCount = static_cast<uint32_t>(dynamic_states.size());
    dynamic_state_create_info.pDynamicStates = dynamic_states.data();

    VkPipelineVertexInputStateCreateInfo vertex_input_create_info{ };
    vertex_input_create_info.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
    VkVertexInputBindingDescription binding_description{ };
    binding_description.binding = 0;
    binding_description.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
    binding_description.stride = sizeof(Mesh::Vertex);
    vertex_input_create_info.vertexBindingDescriptionCount = 1;
    vertex_input_create_info.pVertexBindingDescriptions = &binding_description;

    array<VkVertexInputAttributeDescription, 5> attribute_descriptions;
    attribute_descriptions[0].binding = 0;
    attribute_descriptions[0].location = 0;
    attribute_descriptions[0].format = VK_FORMAT_R32G32B32A32_SFLOAT;
    attribute_descriptions[0].offset = offsetof(Mesh::Vertex, position);

    attribute_descriptions[1].binding = 0;
    attribute_descriptions[1].location = 1;
    attribute_descriptions[1].format = VK_FORMAT_R32G32B32A32_SFLOAT;
    attribute_descriptions[1].offset = offsetof(Mesh::Vertex, colour);

    attribute_descriptions[2].binding = 0;
    attribute_descriptions[2].location = 2;
    attribute_descriptions[2].format = VK_FORMAT_R32G32B32A32_SFLOAT;
    attribute_descriptions[2].offset = offsetof(Mesh::Vertex, normal);

    attribute_descriptions[3].binding = 0;
    attribute_descriptions[3].location = 3;
    attribute_descriptions[3].format = VK_FORMAT_R32G32B32A32_SFLOAT;
    attribute_descriptions[3].offset = offsetof(Mesh::Vertex, tangent);

    attribute_descriptions[4].binding = 0;
    attribute_descriptions[4].location = 4;
    attribute_descriptions[4].format = VK_FORMAT_R32G32_SFLOAT;
    attribute_descriptions[4].offset = offsetof(Mesh::Vertex, uv);
    vertex_input_create_info.vertexAttributeDescriptionCount = static_cast<uint32_t>(attribute_descriptions.size());
    vertex_input_create_info.pVertexAttributeDescriptions = attribute_descriptions.data();

    VkPipelineInputAssemblyStateCreateInfo input_assembly_create_info{ };
    input_assembly_create_info.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
    input_assembly_create_info.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    input_assembly_create_info.primitiveRestartEnable = VK_FALSE;

    VkPipelineViewportStateCreateInfo viewport_state{ };
    viewport_state.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
    viewport_state.viewportCount = 1;
    viewport_state.scissorCount = 1;

    VkPipelineRasterizationStateCreateInfo rasterizer{ };
    rasterizer.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
    rasterizer.depthClampEnable = VK_FALSE;
    rasterizer.rasterizerDiscardEnable = VK_FALSE;
    rasterizer.polygonMode = draw_wireframe ? VK_POLYGON_MODE_LINE : VK_POLYGON_MODE_FILL;
    rasterizer.lineWidth = 1.0f;
    rasterizer.cullMode = backface_cull ? VK_CULL_MODE_BACK_BIT : VK_CULL_MODE_NONE;
    rasterizer.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;
    rasterizer.depthBiasEnable = VK_FALSE;

    VkPipelineMultisampleStateCreateInfo multisampling{ };
    multisampling.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
    multisampling.sampleShadingEnable = VK_FALSE;
    multisampling.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;

    VkPipelineDepthStencilStateCreateInfo depth{ };
    depth.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
    depth.depthCompareOp = VK_COMPARE_OP_LESS;
    depth.depthWriteEnable = static_cast<VkBool32>(depth_write_enable);
    depth.depthTestEnable = static_cast<VkBool32>(depth_test_enable);
    depth.depthBoundsTestEnable = VK_FALSE;
    depth.stencilTestEnable = false;

    vector<VkPipelineColorBlendAttachmentState> colour_attachment_blends;
    VkPipelineColorBlendAttachmentState colour_blend_attachment{ };
    colour_blend_attachment.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
    colour_blend_attachment.blendEnable = VK_TRUE;
    colour_blend_attachment.srcColorBlendFactor = VK_BLEND_FACTOR_SRC_ALPHA;
    colour_blend_attachment.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
    colour_blend_attachment.colorBlendOp = VK_BLEND_OP_ADD;
    colour_blend_attachment.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
    colour_blend_attachment.dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;
    colour_blend_attachment.alphaBlendOp = VK_BLEND_OP_ADD;
    colour_attachment_blends.push_back(colour_blend_attachment);

    VkPipelineColorBlendStateCreateInfo color_blending{ };
    color_blending.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
    color_blending.logicOpEnable = VK_FALSE;
    color_blending.attachmentCount = static_cast<uint32_t>(colour_attachment_blends.size());
    color_blending.pAttachments = colour_attachment_blends.data();

    vector<VkPipelineShaderStageCreateInfo> shader_stages;
    VkPipelineShaderStageCreateInfo stage{ };
    stage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    stage.stage = VK_SHADER_STAGE_VERTEX_BIT;
    stage.module = static_cast<VkShaderModule>(vert_module);
    stage.pName = "main";
    shader_stages.push_back(stage);

    stage.stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    stage.module = static_cast<VkShaderModule>(frag_module);
    shader_stages.push_back(stage);

    VkGraphicsPipelineCreateInfo pipeline_create_info{ };
    pipeline_create_info.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
    pipeline_create_info.stageCount = static_cast<uint32_t>(shader_stages.size());
    pipeline_create_info.pStages = shader_stages.data();
    pipeline_create_info.pVertexInputState = &vertex_input_create_info;
    pipeline_create_info.pInputAssemblyState = &input_assembly_create_info;
    pipeline_create_info.pViewportState = &viewport_state;
    pipeline_create_info.pRasterizationState = &rasterizer;
    pipeline_create_info.pMultisampleState = &multisampling;
    pipeline_create_info.pDepthStencilState = &depth;
    pipeline_create_info.pColorBlendState = &color_blending;
    pipeline_create_info.pDynamicState = &dynamic_state_create_info;
    pipeline_create_info.layout = static_cast<VkPipelineLayout>(pipeline_layout);
    pipeline_create_info.renderPass = static_cast<VkRenderPass>(RenderServer::getRenderPass());
    pipeline_create_info.subpass = 0;

    VkPipeline pipeline = VK_NULL_HANDLE;
    if (vkCreateGraphicsPipelines(static_cast<VkDevice>(RenderServer::getDevice()), VK_NULL_HANDLE, 1, &pipeline_create_info, nullptr, &pipeline) != VK_SUCCESS)
    {
        Logger::logMessage(Logger::MEDIUM_ERROR, "vkCreateGraphicsPipelines failed!");
        return 0;
    }

    return pipeline;
}

void Shader::bind(GPUHandle command_buffer, uint32_t frame_index) const
{
    RenderServer::setPipelineLayout(pipeline_layout);
}

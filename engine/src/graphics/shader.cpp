#include <graphics.h>

#include <filesystem.h>
#include <logger.h>
#include <vulkan/vulkan.hpp>
#include <iostream>

using namespace PEngine;
using namespace std;

UniformBuffer::UniformBuffer(uint32_t descriptorSetIndex, GPUHandle descriptorSetLayout, size_t uniformBufferSize)
{
	m_setIndex = descriptorSetIndex;

	m_liveUniformBuffer.resize(uniformBufferSize);
	m_buffers.resize(RenderServer::GetFramesInFlight());
	for (auto& [uniformBuffer, memory] : m_buffers)
	{
        VkBufferCreateInfo bufferCreateInfo{ };
        bufferCreateInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
        bufferCreateInfo.size = uniformBufferSize;
        bufferCreateInfo.usage = VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT;
        bufferCreateInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

        if (vkCreateBuffer(static_cast<VkDevice>(RenderServer::GetDevice()), &bufferCreateInfo, nullptr, reinterpret_cast<VkBuffer*>(&uniformBuffer)) != VK_SUCCESS)
            LOG_CRITICAL("vkCreateBuffer failed!");

        // then we need to find appropriate memory
        VkMemoryRequirements memoryRequirements;
        vkGetBufferMemoryRequirements(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkBuffer>(uniformBuffer), &memoryRequirements);

        // and allocate it
        VkMemoryAllocateInfo allocate_info{ };
        allocate_info.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        allocate_info.allocationSize = memoryRequirements.size;
        allocate_info.memoryTypeIndex = FindMemoryType(memoryRequirements.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

        if (vkAllocateMemory(static_cast<VkDevice>(RenderServer::GetDevice()), &allocate_info, nullptr, reinterpret_cast<VkDeviceMemory*>(&memory)) != VK_SUCCESS)
            LOG_CRITICAL("vkAllocateMemory failed!");

        // and bind it to our buffer
        vkBindBufferMemory(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkBuffer>(uniformBuffer), static_cast<VkDeviceMemory>(memory), 0);
	}

	const vector<VkDescriptorSetLayout> setLayouts(m_buffers.size(), static_cast<VkDescriptorSetLayout>(descriptorSetLayout));
	VkDescriptorSetAllocateInfo descriptorSetAllocInfo{ };
	descriptorSetAllocInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
	descriptorSetAllocInfo.descriptorPool = static_cast<VkDescriptorPool>(RenderServer::GetDescriptorPool());
	descriptorSetAllocInfo.descriptorSetCount = static_cast<uint32_t>(m_buffers.size());
	descriptorSetAllocInfo.pSetLayouts = setLayouts.data();
	m_descriptorSets.resize(m_buffers.size());
    if (vkAllocateDescriptorSets(static_cast<VkDevice>(RenderServer::GetDevice()), &descriptorSetAllocInfo, reinterpret_cast<VkDescriptorSet*>(m_descriptorSets.data())) != VK_SUCCESS)
        LOG_CRITICAL("vkAllocateDescriptorSets failed!");

    for (size_t i = 0; i < m_descriptorSets.size(); ++i)
    {
        VkWriteDescriptorSet descriptorWrite{ };
        descriptorWrite.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        descriptorWrite.dstSet = static_cast<VkDescriptorSet>(m_descriptorSets[i]);
        descriptorWrite.dstBinding = 0;
        descriptorWrite.dstArrayElement = 0;
        descriptorWrite.descriptorCount = 1;

        VkDescriptorBufferInfo bufferInfo{ };
        VkDescriptorImageInfo image_info{ };
        bufferInfo.buffer = static_cast<VkBuffer>(m_buffers[i].first);
        bufferInfo.offset = 0;
        bufferInfo.range = static_cast<VkDeviceSize>(m_liveUniformBuffer.size());
        descriptorWrite.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
        descriptorWrite.pBufferInfo = &bufferInfo;
        vkUpdateDescriptorSets(static_cast<VkDevice>(RenderServer::GetDevice()), 1, &descriptorWrite, 0, nullptr);
    }
}

UniformBuffer::~UniformBuffer()
{
    RenderServer::WaitIdle();
    vkFreeDescriptorSets(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkDescriptorPool>(RenderServer::GetDescriptorPool()), static_cast<uint32_t>(m_descriptorSets.size()), reinterpret_cast<VkDescriptorSet*>(m_descriptorSets.data()));
    m_descriptorSets.clear();
    for (auto& [buffer, memory] : m_buffers)
    {
        vkDestroyBuffer(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkBuffer>(buffer), nullptr);
        vkFreeMemory(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkDeviceMemory>(memory), nullptr);
    }
    m_buffers.clear();
    m_liveUniformBuffer.clear();
}

void UniformBuffer::SetTexture(uint32_t binding, const std::shared_ptr<Texture> texture)
{
    m_textures[binding] = texture;
    for (size_t i = 0; i < m_descriptorSets.size(); ++i)
    {
        VkWriteDescriptorSet descriptorWrite{ };
        descriptorWrite.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        descriptorWrite.dstSet = static_cast<VkDescriptorSet>(m_descriptorSets[i]);
        descriptorWrite.dstBinding = binding;
        descriptorWrite.dstArrayElement = 0;
        descriptorWrite.descriptorCount = 1;

        VkDescriptorBufferInfo buffer_info{ };
        VkDescriptorImageInfo imageInfo{ };
        imageInfo.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        if (texture)
        {
            imageInfo.imageView = static_cast<VkImageView>(texture->GetView());
            imageInfo.sampler = static_cast<VkSampler>(texture->GetSampler());
        }
        else
        {
            imageInfo.imageView = VK_NULL_HANDLE;
            imageInfo.sampler = VK_NULL_HANDLE;
        }
        descriptorWrite.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        descriptorWrite.pImageInfo = &imageInfo;
        vkUpdateDescriptorSets(static_cast<VkDevice>(RenderServer::GetDevice()), 1, &descriptorWrite, 0, nullptr);
    }
}

void UniformBuffer::Bind(GPUHandle commandBuffer, uint32_t frameIndex) const
{
    void* mappedMemory = nullptr;
    vkMapMemory(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkDeviceMemory>(m_buffers[frameIndex].second), 0, m_liveUniformBuffer.size(), 0, &mappedMemory);
    memcpy(mappedMemory, m_liveUniformBuffer.data(), m_liveUniformBuffer.size());
    vkUnmapMemory(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkDeviceMemory>(m_buffers[frameIndex].second));
    VkDescriptorSet bindingSet = static_cast<VkDescriptorSet>(m_descriptorSets[frameIndex]);
    vkCmdBindDescriptorSets(static_cast<VkCommandBuffer>(commandBuffer), VK_PIPELINE_BIND_POINT_GRAPHICS, static_cast<VkPipelineLayout>(RenderServer::GetPipelineLayout()), m_setIndex, 1, &bindingSet, 0, nullptr);
}

Shader::Shader(string compiledPathBase, size_t uniformBufferSize, size_t textureBindings)
{
    m_uniformSize = uniformBufferSize;

    vector<uint8_t> vertBlob = Filesystem::Load(compiledPathBase + ".vert.spv");
    vector<uint8_t> fragBlob = Filesystem::Load(compiledPathBase + ".frag.spv");

    if (vertBlob.empty() || fragBlob.empty())
    {
        LOG_ERROR("unable to load shader!");
        return;
    }

    // create shader modules
    VkShaderModuleCreateInfo createInfo{ };
    createInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
    createInfo.codeSize = vertBlob.size();
    createInfo.pCode = reinterpret_cast<uint32_t*>(vertBlob.data());
    if (vkCreateShaderModule(static_cast<VkDevice>(RenderServer::GetDevice()), &createInfo, nullptr, reinterpret_cast<VkShaderModule*>(&m_vertModule)) != VK_SUCCESS)
    {
        LOG_ERROR("vkCreateShaderModule failed!");
        return;
    }

    createInfo.codeSize = fragBlob.size();
    createInfo.pCode = reinterpret_cast<uint32_t*>(fragBlob.data());
    if (vkCreateShaderModule(static_cast<VkDevice>(RenderServer::GetDevice()), &createInfo, nullptr, reinterpret_cast<VkShaderModule*>(&m_fragModule)) != VK_SUCCESS)
    {
        LOG_ERROR("vkCreateShaderModule failed!");
        return;
    }

    // create descriptor set layout
    vector<VkDescriptorSetLayoutBinding> layoutBindings;
    VkDescriptorSetLayoutBinding layoutBinding{ };
    layoutBinding.binding = 0;
    layoutBinding.descriptorType =  VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    layoutBinding.descriptorCount = 1;
    layoutBinding.pImmutableSamplers = nullptr;
    layoutBinding.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
    layoutBindings.push_back(layoutBinding);

    for (size_t i = 0; i < textureBindings; ++i)
    {
        layoutBinding.binding = static_cast<uint32_t>(i + 1);
        layoutBinding.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        layoutBinding.descriptorCount = 1;
        layoutBinding.pImmutableSamplers = nullptr;
        layoutBinding.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
        layoutBindings.push_back(layoutBinding);
    }

    VkDescriptorSetLayoutCreateInfo setLayoutCreateInfo{ };
    setLayoutCreateInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    setLayoutCreateInfo.bindingCount = static_cast<uint32_t>(layoutBindings.size());
    setLayoutCreateInfo.pBindings = layoutBindings.data();

    if (vkCreateDescriptorSetLayout(static_cast<VkDevice>(RenderServer::GetDevice()), &setLayoutCreateInfo, nullptr, reinterpret_cast<VkDescriptorSetLayout*>(&m_descriptorSetLayout)) != VK_SUCCESS)
    {
        LOG_ERROR("vkCreateDescriptorSetLayout failed!");
        return;
    }

    VkPipelineLayoutCreateInfo layoutCreateInfo{ };
    layoutCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    layoutCreateInfo.setLayoutCount = 3;
    const VkDescriptorSetLayout layouts[3] =
    {
        static_cast<VkDescriptorSetLayout>(RenderServer::GetSceneDescriptorSetLayout()),
        static_cast<VkDescriptorSetLayout>(RenderServer::GetObjectDescriptorSetLayout()),
        static_cast<VkDescriptorSetLayout>(m_descriptorSetLayout)
    };
    layoutCreateInfo.pSetLayouts = layouts;

    if (vkCreatePipelineLayout(static_cast<VkDevice>(RenderServer::GetDevice()), &layoutCreateInfo, nullptr, reinterpret_cast<VkPipelineLayout*>(&m_pipelineLayout)) != VK_SUCCESS)
    {
        LOG_ERROR("vkCreatePipelineLayout failed!");
        return;
    }
}

Shader::~Shader()
{
    RenderServer::WaitIdle();
    vkDestroyPipelineLayout(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkPipelineLayout>(m_pipelineLayout), nullptr);
    vkDestroyDescriptorSetLayout(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkDescriptorSetLayout>(m_descriptorSetLayout), nullptr);

    vkDestroyShaderModule(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkShaderModule>(m_vertModule), nullptr);
    vkDestroyShaderModule(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkShaderModule>(m_fragModule), nullptr);
}

GPUHandle Shader::CreatePipeline(bool backfaceCull, bool drawWireframe, bool depthWriteEnable, bool depthTestEnable, GPUHandle renderPass)
{
    if (m_fragModule == VK_NULL_HANDLE || m_vertModule == VK_NULL_HANDLE)
    {
        LOG_ERROR("cannot create pipeline for shader: it could not be compiled!");
        return VK_NULL_HANDLE;
    }

    array<VkDynamicState, 2> dynamicStates =
    {
        VK_DYNAMIC_STATE_VIEWPORT,
        VK_DYNAMIC_STATE_SCISSOR
    };

    VkPipelineDynamicStateCreateInfo dynamicStateCreateInfo{ };
    dynamicStateCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
    dynamicStateCreateInfo.dynamicStateCount = static_cast<uint32_t>(dynamicStates.size());
    dynamicStateCreateInfo.pDynamicStates = dynamicStates.data();

    VkPipelineVertexInputStateCreateInfo vertexInputCreateInfo{ };
    vertexInputCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
    VkVertexInputBindingDescription bindingDescription{ };
    bindingDescription.binding = 0;
    bindingDescription.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
    bindingDescription.stride = sizeof(Mesh::Vertex);
    vertexInputCreateInfo.vertexBindingDescriptionCount = 1;
    vertexInputCreateInfo.pVertexBindingDescriptions = &bindingDescription;

    array<VkVertexInputAttributeDescription, 5> attributeDescriptions;
    attributeDescriptions[0].binding = 0;
    attributeDescriptions[0].location = 0;
    attributeDescriptions[0].format = VK_FORMAT_R32G32B32A32_SFLOAT;
    attributeDescriptions[0].offset = offsetof(Mesh::Vertex, position);

    attributeDescriptions[1].binding = 0;
    attributeDescriptions[1].location = 1;
    attributeDescriptions[1].format = VK_FORMAT_R32G32B32A32_SFLOAT;
    attributeDescriptions[1].offset = offsetof(Mesh::Vertex, colour);

    attributeDescriptions[2].binding = 0;
    attributeDescriptions[2].location = 2;
    attributeDescriptions[2].format = VK_FORMAT_R32G32B32A32_SFLOAT;
    attributeDescriptions[2].offset = offsetof(Mesh::Vertex, normal);

    attributeDescriptions[3].binding = 0;
    attributeDescriptions[3].location = 3;
    attributeDescriptions[3].format = VK_FORMAT_R32G32B32A32_SFLOAT;
    attributeDescriptions[3].offset = offsetof(Mesh::Vertex, tangent);

    attributeDescriptions[4].binding = 0;
    attributeDescriptions[4].location = 4;
    attributeDescriptions[4].format = VK_FORMAT_R32G32_SFLOAT;
    attributeDescriptions[4].offset = offsetof(Mesh::Vertex, uv);
    vertexInputCreateInfo.vertexAttributeDescriptionCount = static_cast<uint32_t>(attributeDescriptions.size());
    vertexInputCreateInfo.pVertexAttributeDescriptions = attributeDescriptions.data();

    VkPipelineInputAssemblyStateCreateInfo inputAssemblyCreateInfo{ };
    inputAssemblyCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
    inputAssemblyCreateInfo.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    inputAssemblyCreateInfo.primitiveRestartEnable = VK_FALSE;

    VkPipelineViewportStateCreateInfo viewportState{ };
    viewportState.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
    viewportState.viewportCount = 1;
    viewportState.scissorCount = 1;

    VkPipelineRasterizationStateCreateInfo rasterizer{ };
    rasterizer.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
    rasterizer.depthClampEnable = VK_FALSE;
    rasterizer.rasterizerDiscardEnable = VK_FALSE;
    rasterizer.polygonMode = drawWireframe ? VK_POLYGON_MODE_LINE : VK_POLYGON_MODE_FILL;
    rasterizer.lineWidth = 1.0f;
    rasterizer.cullMode = backfaceCull ? VK_CULL_MODE_BACK_BIT : VK_CULL_MODE_NONE;
    rasterizer.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;
    rasterizer.depthBiasEnable = VK_FALSE;

    VkPipelineMultisampleStateCreateInfo multisampling{ };
    multisampling.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
    multisampling.sampleShadingEnable = VK_FALSE;
    multisampling.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;

    VkPipelineDepthStencilStateCreateInfo depth{ };
    depth.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
    depth.depthCompareOp = VK_COMPARE_OP_LESS;
    depth.depthWriteEnable = static_cast<VkBool32>(depthWriteEnable);
    depth.depthTestEnable = static_cast<VkBool32>(depthTestEnable);
    depth.depthBoundsTestEnable = VK_FALSE;
    depth.stencilTestEnable = false;

    vector<VkPipelineColorBlendAttachmentState> colourAttachmentBlends;
    VkPipelineColorBlendAttachmentState colourBlendAttachment{ };
    colourBlendAttachment.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
    colourBlendAttachment.blendEnable = VK_TRUE;
    colourBlendAttachment.srcColorBlendFactor = VK_BLEND_FACTOR_SRC_ALPHA;
    colourBlendAttachment.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
    colourBlendAttachment.colorBlendOp = VK_BLEND_OP_ADD;
    colourBlendAttachment.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
    colourBlendAttachment.dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;
    colourBlendAttachment.alphaBlendOp = VK_BLEND_OP_ADD;
    colourAttachmentBlends.push_back(colourBlendAttachment);

    VkPipelineColorBlendStateCreateInfo colorBlending{ };
    colorBlending.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
    colorBlending.logicOpEnable = VK_FALSE;
    colorBlending.attachmentCount = static_cast<uint32_t>(colourAttachmentBlends.size());
    colorBlending.pAttachments = colourAttachmentBlends.data();

    vector<VkPipelineShaderStageCreateInfo> shaderStages;
    VkPipelineShaderStageCreateInfo stage{ };
    stage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    stage.stage = VK_SHADER_STAGE_VERTEX_BIT;
    stage.module = static_cast<VkShaderModule>(m_vertModule);
    stage.pName = "main";
    shaderStages.push_back(stage);

    stage.stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    stage.module = static_cast<VkShaderModule>(m_fragModule);
    shaderStages.push_back(stage);

    VkGraphicsPipelineCreateInfo pipelineCreateInfo{ };
    pipelineCreateInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
    pipelineCreateInfo.stageCount = static_cast<uint32_t>(shaderStages.size());
    pipelineCreateInfo.pStages = shaderStages.data();
    pipelineCreateInfo.pVertexInputState = &vertexInputCreateInfo;
    pipelineCreateInfo.pInputAssemblyState = &inputAssemblyCreateInfo;
    pipelineCreateInfo.pViewportState = &viewportState;
    pipelineCreateInfo.pRasterizationState = &rasterizer;
    pipelineCreateInfo.pMultisampleState = &multisampling;
    pipelineCreateInfo.pDepthStencilState = &depth;
    pipelineCreateInfo.pColorBlendState = &colorBlending;
    pipelineCreateInfo.pDynamicState = &dynamicStateCreateInfo;
    pipelineCreateInfo.layout = static_cast<VkPipelineLayout>(m_pipelineLayout);
    pipelineCreateInfo.renderPass = static_cast<VkRenderPass>(renderPass);
    pipelineCreateInfo.subpass = 0;

    VkPipeline pipeline = VK_NULL_HANDLE;
    if (vkCreateGraphicsPipelines(static_cast<VkDevice>(RenderServer::GetDevice()), VK_NULL_HANDLE, 1, &pipelineCreateInfo, nullptr, &pipeline) != VK_SUCCESS)
    {
        LOG_ERROR("vkCreateGraphicsPipelines failed!");
        return 0;
    }

    return pipeline;
}

void Shader::Bind(GPUHandle commandBuffer, uint32_t frameIndex) const
{
    RenderServer::SetPipelineLayout(m_pipelineLayout);
}

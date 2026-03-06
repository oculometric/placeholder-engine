#include <graphics.h>
#include <logger.h>

#include <iostream>
#include <vulkan/vulkan.hpp>
#define GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_VULKAN
#include <glfw/glfw3.h>
#include <map>
#include <set>
#include <optional>
#include <algorithm>
#include <filesystem>
#include <glm/gtc/matrix_transform.hpp>

using namespace PEngine;
using namespace std;

static RenderServer* render_server = nullptr;

struct QueueFamilies
{
    std::optional<uint32_t> graphics_family;
    std::optional<uint32_t> present_family;
};

QueueFamilies getQueueFamilies(const VkPhysicalDevice device, const VkSurfaceKHR surface)
{
    QueueFamilies families;

    uint32_t queue_family_count = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(device, &queue_family_count, nullptr);
    vector<VkQueueFamilyProperties> queue_families(queue_family_count);
    vkGetPhysicalDeviceQueueFamilyProperties(device, &queue_family_count, queue_families.data());
    int i = 0;
    for (const auto& queueFamily : queue_families)
    {
        if (queueFamily.queueFlags & VK_QUEUE_GRAPHICS_BIT)
            families.graphics_family = i;
        VkBool32 queue_has_present_support = false;
        vkGetPhysicalDeviceSurfaceSupportKHR(device, i, surface, &queue_has_present_support);
        if (queue_has_present_support)
            families.present_family = i;

        ++i;
    }

    return families;
}

struct SwapchainSupportInfo
{
    VkSurfaceCapabilitiesKHR surface_capabilities{ };
    std::vector<VkSurfaceFormatKHR> surface_formats;
    std::vector<VkPresentModeKHR> present_modes;
};

SwapchainSupportInfo getSwapchainSupportInfo(const VkPhysicalDevice device, const VkSurfaceKHR surface)
{
    SwapchainSupportInfo info;

    vkGetPhysicalDeviceSurfaceCapabilitiesKHR(device, surface, &(info.surface_capabilities));

    uint32_t format_count;
    vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, &format_count, nullptr);
    if (format_count != 0)
    {
        info.surface_formats.resize(format_count);
        vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, &format_count, info.surface_formats.data());
    }

    uint32_t mode_count;
    vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface, &mode_count, nullptr);
    if (mode_count != 0)
    {
        info.present_modes.resize(mode_count);
        vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface, &mode_count, info.present_modes.data());
    }

    return info;
}

glm::u32vec2 getIdealExtent(const SwapchainSupportInfo& info, const uint32_t window_width, const uint32_t window_height)
{
    if (info.surface_capabilities.currentExtent.width != numeric_limits<uint32_t>::max())
        return { info.surface_capabilities.currentExtent.width, info.surface_capabilities.currentExtent.height };
    else
    {
        VkExtent2D actual_extent =
        {
            window_width,
            window_height
        };

        actual_extent.width = clamp(actual_extent.width, info.surface_capabilities.minImageExtent.width, info.surface_capabilities.maxImageExtent.width);
        actual_extent.height = clamp(actual_extent.height, info.surface_capabilities.minImageExtent.height, info.surface_capabilities.maxImageExtent.height);

        return { actual_extent.width, actual_extent.height };
    }
}

VkSurfaceFormatKHR getIdealSurfaceFormat(const SwapchainSupportInfo& info)
{
    for (const VkSurfaceFormatKHR& format : info.surface_formats)
    {
        if (format.format == VK_FORMAT_B8G8R8A8_SRGB && format.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)
            return format;
    }

    return info.surface_formats[0];
}

bool RenderServer::init()
{
    bool success = false;
    auto _ = new RenderServer(success);

    if (!success)
    {
    	return false;
    }


    return true;
}

void RenderServer::destroy()
{
    if (render_server)
    {
        delete render_server;
        render_server = nullptr;
    }
    else
    {
    	LOG_WARNING("Render Server has already been shutdown! Did you mean to call destroy?");

    }
}

GPUHandle RenderServer::getDevice()
{
    return render_server->logical_device;
}

GPUHandle RenderServer::getPhysicalDevice()
{
    return render_server->physical_device;
}

uint32_t RenderServer::getFramesInFlight()
{
    return render_server->MAX_FRAMES_IN_FLIGHT;
}

GPUHandle RenderServer::getGraphicsQueue()
{
    return render_server->graphics_queue;
}

GPUHandle RenderServer::getDescriptorPool()
{
    return render_server->descriptor_pool;
}

GPUHandle RenderServer::getSceneDescriptorSetLayout()
{
    return render_server->scene_descriptor_set_layout;
}

GPUHandle RenderServer::getObjectDescriptorSetLayout()
{
    return render_server->object_descriptor_set_layout;
}

GPUHandle RenderServer::getCommandPool()
{
    return render_server->command_pool;
}

GPUHandle RenderServer::getPipelineLayout()
{
    return render_server->current_pipeline_layout;
}

GPUHandle RenderServer::getRenderPass()
{
    return render_server->render_pass->getHandle();
}

void RenderServer::setPipelineLayout(GPUHandle pipeline_layout)
{
    render_server->current_pipeline_layout = pipeline_layout;
}

bool RenderServer::shouldWindowClose()
{
    return glfwWindowShouldClose(static_cast<GLFWwindow*>(render_server->window));
}

GPUHandle RenderServer::getWindow()
{
    return render_server->window;
}

glm::u32vec2 RenderServer::getWindowSize()
{
    return render_server->swapchain->getExtent();
}

void RenderServer::setWindowTitle(std::string title)
{
    glfwSetWindowTitle(static_cast<GLFWwindow*>(render_server->window), title.c_str());
}

void RenderServer::renderFrame()
{
    static size_t frame_index = 0;

    glfwPollEvents();
    if (glfwGetWindowAttrib(static_cast<GLFWwindow*>(render_server->window), GLFW_ICONIFIED)
        || !glfwGetWindowAttrib(static_cast<GLFWwindow*>(render_server->window), GLFW_VISIBLE))
        return;

    ++frame_index;

    vkWaitForFences(static_cast<VkDevice>(render_server->logical_device), 1,
        reinterpret_cast<VkFence*>(&render_server->in_flight_fences[frame_index % render_server->MAX_FRAMES_IN_FLIGHT]), VK_TRUE, UINT64_MAX);
    vkResetFences(static_cast<VkDevice>(render_server->logical_device), 1,
        reinterpret_cast<VkFence*>(&render_server->in_flight_fences[frame_index % render_server->MAX_FRAMES_IN_FLIGHT]));

    uint32_t image_index;
    vkAcquireNextImageKHR(static_cast<VkDevice>(render_server->logical_device),
        static_cast<VkSwapchainKHR>(render_server->swapchain->getSwapchain()), UINT64_MAX,
        static_cast<VkSemaphore>(render_server->image_available_semaphores[frame_index % render_server->MAX_FRAMES_IN_FLIGHT]), VK_NULL_HANDLE, &image_index);

    VkCommandBuffer cmd_buf = static_cast<VkCommandBuffer>(render_server->command_buffers[image_index]);
    render_server->recordRenderCommands(cmd_buf, image_index);

    VkSubmitInfo submit_info{ };
    submit_info.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    const VkSemaphore wait_semaphores[] = { static_cast<VkSemaphore>(render_server->image_available_semaphores[frame_index % render_server->MAX_FRAMES_IN_FLIGHT]) };
    constexpr VkPipelineStageFlags wait_stages[] = { VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT };
    const VkSemaphore signal_semaphores[] = { static_cast<VkSemaphore>(render_server->render_finished_semaphores[image_index]) };
    submit_info.waitSemaphoreCount = 1;
    submit_info.pWaitSemaphores = wait_semaphores;
    submit_info.pWaitDstStageMask = wait_stages;
    submit_info.commandBufferCount = 1;
    submit_info.pCommandBuffers = &cmd_buf;
    submit_info.signalSemaphoreCount = 1;
    submit_info.pSignalSemaphores = signal_semaphores;
    if (vkQueueSubmit(static_cast<VkQueue>(render_server->graphics_queue), 1, &submit_info,
        reinterpret_cast<VkFence>(render_server->in_flight_fences[frame_index % render_server->MAX_FRAMES_IN_FLIGHT])) != VK_SUCCESS)
        LOG_CRITICAL("vkQueueSubmit failed!");

    VkPresentInfoKHR present_info{ };
    present_info.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
    present_info.waitSemaphoreCount = 1;
    present_info.pWaitSemaphores = signal_semaphores;
    const VkSwapchainKHR swapchains[] = { static_cast<VkSwapchainKHR>(render_server->swapchain->getSwapchain()) };
    present_info.swapchainCount = 1;
    present_info.pSwapchains = swapchains;
    present_info.pImageIndices = &image_index;
    if (vkQueuePresentKHR(static_cast<VkQueue>(render_server->present_queue), &present_info) != VK_SUCCESS)
        LOG_CRITICAL("vkQueuePresentKHR failed!");
}

//#define VK_DEBUG

// TODO: should be removed once the scene graph is in!
static SceneUniforms test_scene_uniforms
{
    glm::lookAt(glm::vec3{0, -2, 2 }, { 0, 0, 1.2 }, { 0, 0, 1 }),
    glm::perspective(glm::radians(60.0f), 1.0f, 0.01f, 100.0f), // TODO: correct aspect, FLIP UPSIDE DOWN!!
    glm::vec2{ 1024, 1024 },
    0.0f
};

static ObjectUniforms test_object_uniforms
{
    glm::mat4(1)
};

RenderServer::RenderServer(bool& init_success)
{
    render_server = this;

    glfwInit();
    if (!initRenderer())
        return;

    render_pass = new RenderPass(swapchain);
    quad_mesh = new Mesh({
                        { { -1, -1, 0, 1 }, {}, {}, {}, { 0, 0 } },
                        { {  1, -1, 0, 1 }, {}, {}, {}, { 1, 0 } },
                        { { -1,  1, 0, 1 }, {}, {}, {}, { 0, 1 } },
                        { {  1,  1, 0, 1 }, {}, {}, {}, { 1, 1 } }
        }, { 0, 3, 1, 0, 2, 3 });

    default_shader = new Shader("res://shaders/psx", sizeof(glm::vec3), 1);

    asha_mesh = Mesh::loadOBJ("res://models/asha.obj");
    asha_texture = Texture::loadImage("res://textures/asha.png");

    default_material = new Material(default_shader, false, false, true, true);
    default_material->getUniforms()->setTexture(1, asha_texture);

    scene_uniforms = new UniformBuffer(0, scene_descriptor_set_layout, sizeof(SceneUniforms));

    test_object_uniform_buffer = new UniformBuffer(1, object_descriptor_set_layout, sizeof(ObjectUniforms));
    test_scene_uniforms.view_to_clip[1][1] *= -1.0f;

    LOG_SUCCESS("Initialised Graphics Server.");
    glfwShowWindow(static_cast<GLFWwindow*>(window));
    init_success = true;
}

RenderServer::~RenderServer()
{
    vkDeviceWaitIdle(static_cast<VkDevice>(logical_device));

    delete asha_mesh;
    delete asha_texture;
    delete test_object_uniform_buffer;
    test_object_uniform_buffer = nullptr;
    delete scene_uniforms;
    scene_uniforms = nullptr;
    delete default_material;
    default_material = nullptr;
    delete default_shader;
    default_shader = nullptr;
    delete quad_mesh;
    quad_mesh = nullptr;
    delete render_pass;
    render_pass = nullptr;

    for (size_t i = 0; i < image_available_semaphores.size(); ++i)
    {
        vkDestroySemaphore(static_cast<VkDevice>(logical_device), static_cast<VkSemaphore>(image_available_semaphores[i]), nullptr);
        vkDestroySemaphore(static_cast<VkDevice>(logical_device), static_cast<VkSemaphore>(render_finished_semaphores[i]), nullptr);
        vkDestroyFence(static_cast<VkDevice>(logical_device), static_cast<VkFence>(in_flight_fences[i]), nullptr);
    }

    vkDestroyCommandPool(static_cast<VkDevice>(logical_device), static_cast<VkCommandPool>(command_pool), nullptr);

    vkDestroyDescriptorPool(static_cast<VkDevice>(logical_device), static_cast<VkDescriptorPool>(descriptor_pool), nullptr);
    vkDestroyDescriptorSetLayout(static_cast<VkDevice>(logical_device), static_cast<VkDescriptorSetLayout>(scene_descriptor_set_layout), nullptr);
    vkDestroyDescriptorSetLayout(static_cast<VkDevice>(logical_device), static_cast<VkDescriptorSetLayout>(object_descriptor_set_layout), nullptr);

    delete swapchain;
    swapchain = nullptr;

    vkDestroyDevice(static_cast<VkDevice>(logical_device), nullptr);
    vkDestroySurfaceKHR(static_cast<VkInstance>(instance), static_cast<VkSurfaceKHR>(surface), nullptr);
    vkDestroyInstance(static_cast<VkInstance>(instance), nullptr);

    LOG_SUCCESS("Render Server Has Been Destroyed. Mission success.");
}

bool RenderServer::initRenderer()
{
    // vulkan instance creation
    {
        // application info
        VkApplicationInfo app_info{ };
        app_info.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
        app_info.pApplicationName = "placeholder-demo";
        app_info.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
        app_info.pEngineName = "placeholder-engine";
        app_info.engineVersion = VK_MAKE_VERSION(0, 1, 0);
        app_info.apiVersion = VK_API_VERSION_1_4;

        // use extensions required by GLFW
        VkInstanceCreateInfo create_info{ };
        create_info.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
        create_info.pApplicationInfo = &app_info;
        uint32_t extension_count;
        auto glfw_extensions = glfwGetRequiredInstanceExtensions(&extension_count);
        vector<const char*> extensions_to_enable(extension_count);
        memcpy(extensions_to_enable.data(), glfw_extensions, extensions_to_enable.size() * sizeof(const char*));
        create_info.enabledExtensionCount = static_cast<uint32_t>(extensions_to_enable.size());
        create_info.ppEnabledExtensionNames = extensions_to_enable.data();

        // apply validation layers for debug
#if defined(VK_DEBUG)
        static const vector<const char*> required_validation_layers =
        {
            "VK_LAYER_KHRONOS_validation"
        };
        uint32_t validation_layer_count;
        vkEnumerateInstanceLayerProperties(&validation_layer_count, nullptr);
        vector<VkLayerProperties> available_validation_layers(validation_layer_count);
        vkEnumerateInstanceLayerProperties(&validation_layer_count, available_validation_layers.data());
        // check if all the required validation layers exist
        set<string> required_layers_unmet(required_validation_layers.begin(), required_validation_layers.end());
        for (const VkLayerProperties& layer : available_validation_layers)
            required_layers_unmet.erase(layer.layerName);
        if (!required_layers_unmet.empty())
            LOG_CRITICAL("validation layer not found: " + *(required_layers_unmet.begin()));
        create_info.enabledLayerCount = static_cast<uint32_t>(required_validation_layers.size());
        create_info.ppEnabledLayerNames = required_validation_layers.data();
#else
        create_info.enabledLayerCount = 0;
#endif
        // create the vulkan instance
        if (vkCreateInstance(&create_info, nullptr, reinterpret_cast<VkInstance*>(&instance)) != VK_SUCCESS)
            LOG_CRITICAL("vkCreateInstance failed!");
    }

    // window creation
    {
        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
        glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
        glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);
        window = glfwCreateWindow(1024, 1024, "placeholder-engine", nullptr, nullptr);
        if (glfwCreateWindowSurface(static_cast<VkInstance>(instance),
            static_cast<GLFWwindow*>(window), nullptr,
            reinterpret_cast<VkSurfaceKHR*>(&surface)) != VK_SUCCESS)
            LOG_CRITICAL("glfwCreateWindowSurface failed!");
    }

    // device creation
    QueueFamilies queue_family_indices;
    {
        // list out physical devices which are vulkan-compatible
        uint32_t physical_device_count = 0;
        vkEnumeratePhysicalDevices(static_cast<VkInstance>(instance), &physical_device_count, nullptr);
        if (physical_device_count == 0)
            LOG_CRITICAL("found no valid VkPhysicalDevice!");
        vector<VkPhysicalDevice> physical_devices(physical_device_count);
        vkEnumeratePhysicalDevices(static_cast<VkInstance>(instance), &physical_device_count, physical_devices.data());

        // score each device
        static const vector<const char*> required_extensions =
        {
            VK_KHR_SWAPCHAIN_EXTENSION_NAME
        };
        multimap<int, VkPhysicalDevice> device_scores;
        for (const VkPhysicalDevice& test_device : physical_devices)
        {
            VkPhysicalDeviceProperties properties;
            vkGetPhysicalDeviceProperties(test_device, &properties);
            VkPhysicalDeviceFeatures features;
            vkGetPhysicalDeviceFeatures(test_device, &features);

            int score = 0;
            switch (properties.deviceType)
            {
            case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU: score += 1000; break;
            case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU:
            case VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU: score += 200; break;
            case VK_PHYSICAL_DEVICE_TYPE_CPU: score += 100; break;
            default:
                break;
            }

            score += static_cast<int>(properties.limits.maxImageDimension2D);

            if (features.fillModeNonSolid == VK_FALSE
                || features.samplerAnisotropy == VK_FALSE
                || features.independentBlend == VK_FALSE)
                score = 0;

            // check that the necessary queues are present
            auto [graphics_family, present_family] = getQueueFamilies(test_device, static_cast<VkSurfaceKHR>(surface));
            if (!graphics_family.has_value()
                || !present_family.has_value())
                score = 0;

            uint32_t extension_count;
            vkEnumerateDeviceExtensionProperties(test_device, nullptr, &extension_count, nullptr);
            vector<VkExtensionProperties> available_extensions(extension_count);
            vkEnumerateDeviceExtensionProperties(test_device, nullptr, &extension_count, available_extensions.data());
            set<string> required_extensions_unmet(required_extensions.begin(), required_extensions.end());
            for (const auto& [extension_name, spec_version] : available_extensions)
                required_extensions_unmet.erase(extension_name);
            if (!required_extensions_unmet.empty())
                score = 0;

            if (score != 0)
            {
                auto swapchain_info = getSwapchainSupportInfo(test_device, static_cast<VkSurfaceKHR>(surface));
                if (swapchain_info.surface_formats.empty() || swapchain_info.present_modes.empty())
                    score = 0;
            }

            device_scores.insert({ score, test_device });
        }
        // check if any of the devices were suitable and use the best one
        if (device_scores.rbegin()->first > 0)
            physical_device = device_scores.rbegin()->second;
        else
            LOG_CRITICAL("unable to find suitable VkPhysicalDevice!");
        VkPhysicalDeviceProperties properties;
        vkGetPhysicalDeviceProperties(static_cast<VkPhysicalDevice>(physical_device), &properties);

        // create queues
        queue_family_indices = getQueueFamilies(static_cast<VkPhysicalDevice>(physical_device), static_cast<VkSurfaceKHR>(surface));
        vector<VkDeviceQueueCreateInfo> queue_create_infos;
        set<uint32_t> unique_queue_families = { queue_family_indices.graphics_family.value(),
                                                queue_family_indices.present_family.value() };
        float queue_priority = 1.0f;
        for (uint32_t family : unique_queue_families)
        {
            VkDeviceQueueCreateInfo queue_create_info{ };
            queue_create_info.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
            queue_create_info.queueFamilyIndex = family;
            queue_create_info.queueCount = 1;
            queue_create_info.pQueuePriorities = &queue_priority;
            queue_create_infos.push_back(queue_create_info);
        }

        VkPhysicalDeviceFeatures features{ };
        features.fillModeNonSolid = VK_TRUE;
        features.samplerAnisotropy = VK_TRUE;
        features.independentBlend = VK_TRUE;

        // actually create the logical device
        VkDeviceCreateInfo device_create_info{ };
        device_create_info.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
        device_create_info.pQueueCreateInfos = queue_create_infos.data();
        device_create_info.queueCreateInfoCount = static_cast<uint32_t>(queue_create_infos.size());
        device_create_info.pEnabledFeatures = &features;
        device_create_info.ppEnabledExtensionNames = required_extensions.data();
        device_create_info.enabledExtensionCount = static_cast<uint32_t>(required_extensions.size());

        if (vkCreateDevice(static_cast<VkPhysicalDevice>(physical_device), &device_create_info, nullptr, reinterpret_cast<VkDevice*>(&logical_device)) != VK_SUCCESS)
            LOG_CRITICAL("vkCreateDevice failed!");

        // extract queues
        vkGetDeviceQueue(static_cast<VkDevice>(logical_device), queue_family_indices.graphics_family.value(), 0, reinterpret_cast<VkQueue*>(&graphics_queue));
        vkGetDeviceQueue(static_cast<VkDevice>(logical_device), queue_family_indices.present_family.value(), 0, reinterpret_cast<VkQueue*>(&present_queue));
    }

    int window_x;
    int window_y;
    glfwGetFramebufferSize(static_cast<GLFWwindow*>(window), &window_x, &window_y);
    const SwapchainSupportInfo support_info = getSwapchainSupportInfo(static_cast<VkPhysicalDevice>(physical_device), static_cast<VkSurfaceKHR>(surface));
    uint32_t image_count = support_info.surface_capabilities.minImageCount + 1;
    if (support_info.surface_capabilities.maxImageCount > 0)
        image_count = std::min(image_count, support_info.surface_capabilities.maxImageCount);
    VkSurfaceFormatKHR surface_format = getIdealSurfaceFormat(support_info);
    swapchain = new Swapchain(getIdealExtent(support_info, window_x, window_y), surface, queue_family_indices.graphics_family.value(), queue_family_indices.present_family.value(), image_count, surface_format.format, surface_format.colorSpace);
    MAX_FRAMES_IN_FLIGHT = swapchain->getImageCount();

    // create descriptor pool etc
    {
        array<VkDescriptorPoolSize, 2> descriptor_pool_sizes;
        descriptor_pool_sizes[0].type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
        descriptor_pool_sizes[0].descriptorCount = static_cast<uint32_t>(4096);
        descriptor_pool_sizes[1].type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        descriptor_pool_sizes[1].descriptorCount = static_cast<uint32_t>(4096);
        VkDescriptorPoolCreateInfo descriptor_pool_create_info{ };
        descriptor_pool_create_info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
        descriptor_pool_create_info.poolSizeCount = static_cast<uint32_t>(descriptor_pool_sizes.size());
        descriptor_pool_create_info.pPoolSizes = descriptor_pool_sizes.data();
        descriptor_pool_create_info.flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT;
        descriptor_pool_create_info.maxSets = static_cast<uint32_t>(8192);

        if (vkCreateDescriptorPool(static_cast<VkDevice>(logical_device), &descriptor_pool_create_info, nullptr, reinterpret_cast<VkDescriptorPool*>(&descriptor_pool)) != VK_SUCCESS)
            LOG_CRITICAL("vkCreateDescriptorPool failed!");

        VkDescriptorSetLayoutBinding uniform_layout_binding{ };
        uniform_layout_binding.binding = 0;
        uniform_layout_binding.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
        uniform_layout_binding.descriptorCount = 1;
        uniform_layout_binding.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;

        VkDescriptorSetLayoutCreateInfo layout_create_info{ };
        layout_create_info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
        layout_create_info.bindingCount = 1;
        layout_create_info.pBindings = &uniform_layout_binding;

        if (vkCreateDescriptorSetLayout(static_cast<VkDevice>(logical_device), &layout_create_info, nullptr, reinterpret_cast<VkDescriptorSetLayout*>(&scene_descriptor_set_layout)) != VK_SUCCESS)
            LOG_CRITICAL("vkCreateDescriptorSetLayout failed!");

        if (vkCreateDescriptorSetLayout(static_cast<VkDevice>(logical_device), &layout_create_info, nullptr, reinterpret_cast<VkDescriptorSetLayout*>(&object_descriptor_set_layout)) != VK_SUCCESS)
            LOG_CRITICAL("vkCreateDescriptorSetLayout failed!");
    }

    // create command pool
    {
        auto [graphics_family, present_family] = getQueueFamilies(static_cast<VkPhysicalDevice>(physical_device), static_cast<VkSurfaceKHR>(surface));

        VkCommandPoolCreateInfo pool_create_info{ };
        pool_create_info.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
        pool_create_info.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
        pool_create_info.queueFamilyIndex = graphics_family.value();

        if (vkCreateCommandPool(static_cast<VkDevice>(logical_device), &pool_create_info, nullptr, reinterpret_cast<VkCommandPool*>(&command_pool)) != VK_SUCCESS)
            LOG_CRITICAL("vkCreateCommandPool failed!");

        for (uint32_t i = 0; i < static_cast<uint32_t>(MAX_FRAMES_IN_FLIGHT); ++i)
        {
            VkCommandBufferAllocateInfo buffer_allocate_info{ };
            buffer_allocate_info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
            buffer_allocate_info.commandPool = static_cast<VkCommandPool>(command_pool);
            buffer_allocate_info.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
            buffer_allocate_info.commandBufferCount = 1;

            VkCommandBuffer buffer;
            if (vkAllocateCommandBuffers(static_cast<VkDevice>(logical_device), &buffer_allocate_info, &buffer) != VK_SUCCESS)
                LOG_CRITICAL("vkAllocateCommandBuffers failed!");
            command_buffers.push_back(buffer);
        }
    }

    // create sync objects
    {
        VkSemaphoreCreateInfo semaphore_create_info{ };
        semaphore_create_info.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
        VkFenceCreateInfo fence_create_info{ };
        fence_create_info.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
        fence_create_info.flags = VK_FENCE_CREATE_SIGNALED_BIT;

        image_available_semaphores.resize(MAX_FRAMES_IN_FLIGHT);
        render_finished_semaphores.resize(MAX_FRAMES_IN_FLIGHT);
        in_flight_fences.resize(MAX_FRAMES_IN_FLIGHT);

        for (uint32_t i = 0; i < MAX_FRAMES_IN_FLIGHT; ++i)
        {
            if (vkCreateSemaphore(static_cast<VkDevice>(logical_device), &semaphore_create_info, nullptr, reinterpret_cast<VkSemaphore*>(&image_available_semaphores[i])) != VK_SUCCESS ||
                vkCreateSemaphore(static_cast<VkDevice>(logical_device), &semaphore_create_info, nullptr, reinterpret_cast<VkSemaphore*>(&render_finished_semaphores[i])) != VK_SUCCESS ||
                vkCreateFence(static_cast<VkDevice>(logical_device), &fence_create_info, nullptr, reinterpret_cast<VkFence*>(&in_flight_fences[i])) != VK_SUCCESS)
                LOG_CRITICAL("vkCreateSemaphore failed!");
        }
    }

    return true;
}

void RenderServer::recordRenderCommands(GPUHandle command_buffer, uint32_t frame_index) const
{
    vkResetCommandBuffer(static_cast<VkCommandBuffer>(command_buffer), 0);
    VkCommandBufferBeginInfo cmd_buffer_begin_info{ };
    cmd_buffer_begin_info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    if (vkBeginCommandBuffer(static_cast<VkCommandBuffer>(command_buffer), &cmd_buffer_begin_info) != VK_SUCCESS)
        LOG_CRITICAL("vkBeginCommandBuffer failed!");

    render_pass->begin(command_buffer, frame_index);

    // TODO: ALL OF THIS BELOW IS TEST CODE. IT SHOULD BE REMOVED WHEN THE SCENE/OBJECT SYSTEM IS IMPLEMENTED

    test_object_uniforms.model_to_world = glm::rotate(test_object_uniforms.model_to_world, glm::radians(2.0f), { 0, 0, 1 });

    static Renderable test_object
    {
        asha_mesh,
        default_material
    };

    default_material->bind(command_buffer, frame_index);

    memcpy(scene_uniforms->getBuffer(), &test_scene_uniforms, sizeof(SceneUniforms));
    scene_uniforms->bind(command_buffer, frame_index);

    memcpy(test_object_uniform_buffer->getBuffer(), &test_object_uniforms, sizeof(ObjectUniforms));
    test_object_uniform_buffer->bind(command_buffer, frame_index);

    test_object.bindAndDraw(command_buffer, frame_index);

    // TODO: scene->draw(command_buffer, image_index);

    vkCmdEndRenderPass(static_cast<VkCommandBuffer>(command_buffer));
    if (vkEndCommandBuffer(static_cast<VkCommandBuffer>(command_buffer)) != VK_SUCCESS)
        LOG_CRITICAL("vkEndCommandBuffer failed!");
}

void Renderable::bindAndDraw(GPUHandle command_buffer, uint32_t frame_index) const
{
    if (!material || !mesh)
        return;
    material->bind(command_buffer, frame_index);
    mesh->draw(command_buffer, frame_index);
}

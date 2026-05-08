#include <graphics.h>

#include <iostream>
#include <map>
#include <thread>
#include <set>
#include <algorithm>
#include <filesystem>
#include <glm/gtc/matrix_transform.hpp>
#include <scene.h>
#include <engine.h>
#include <logger.h>
#include <vulkan/vulkan.hpp>
#if !defined(XR_RENDERING)
#define GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <imgui/imgui.h>
#include <imgui/backends/imgui_impl_glfw.h>
#include <imgui/backends/imgui_impl_vulkan.h>
#else
#include <xr_graphics.h>
#include "xr_helper.h"
#endif

using namespace PEngine;
using namespace std;

static RenderServer* s_instance = nullptr;

RenderServer::QueueFamilies GetQueueFamilies(const VkPhysicalDevice device, const VkSurfaceKHR surface)
{
    RenderServer::QueueFamilies families;

    uint32_t queueFamilyCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, nullptr);
    vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
    vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, queueFamilies.data());
    int i = 0;
    for (const auto& queueFamily : queueFamilies)
    {
        if (queueFamily.queueFlags & VK_QUEUE_GRAPHICS_BIT)
            families.m_graphicsFamily = i;
#if !defined(XR_RENDERING)
        VkBool32 queueHasPresentSupport = false;
        vkGetPhysicalDeviceSurfaceSupportKHR(device, i, surface, &queueHasPresentSupport);
        if (queueHasPresentSupport)
            families.m_presentFamily = i;
#endif
        ++i;
    }

    return families;
}

struct SwapchainSupportInfo
{
    VkSurfaceCapabilitiesKHR m_surfaceCapabilities{ };
    vector<VkSurfaceFormatKHR> m_surfaceFormats;
    vector<VkPresentModeKHR> m_presentModes;
};

SwapchainSupportInfo GetSwapchainSupportInfo(const VkPhysicalDevice device, const VkSurfaceKHR surface)
{
    SwapchainSupportInfo info;

    vkGetPhysicalDeviceSurfaceCapabilitiesKHR(device, surface, &(info.m_surfaceCapabilities));

    uint32_t formatCount;
    vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, &formatCount, nullptr);
    if (formatCount != 0)
    {
        info.m_surfaceFormats.resize(formatCount);
        vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, &formatCount, info.m_surfaceFormats.data());
    }

    uint32_t modeCount;
    vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface, &modeCount, nullptr);
    if (modeCount != 0)
    {
        info.m_presentModes.resize(modeCount);
        vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface, &modeCount, info.m_presentModes.data());
    }

    return info;
}

glm::u32vec2 GetIdealExtent(const SwapchainSupportInfo& info, const uint32_t windowWidth, const uint32_t windowHeight)
{
    if (info.m_surfaceCapabilities.currentExtent.width != numeric_limits<uint32_t>::max())
        return { info.m_surfaceCapabilities.currentExtent.width, info.m_surfaceCapabilities.currentExtent.height };
    else
    {
        VkExtent2D actualExtent =
        {
            windowWidth,
            windowHeight
        };

        actualExtent.width = clamp(actualExtent.width, info.m_surfaceCapabilities.minImageExtent.width, info.m_surfaceCapabilities.maxImageExtent.width);
        actualExtent.height = clamp(actualExtent.height, info.m_surfaceCapabilities.minImageExtent.height, info.m_surfaceCapabilities.maxImageExtent.height);

        return { actualExtent.width, actualExtent.height };
    }
}

VkSurfaceFormatKHR GetIdealSurfaceFormat(const SwapchainSupportInfo& info)
{
    for (const VkSurfaceFormatKHR& format : info.m_surfaceFormats)
    {
        if (format.format == Swapchain::GetSwapchainImageFormat() && format.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)
            return format;
    }

    return info.m_surfaceFormats[0];
}

bool RenderServer::Init(const std::string& splash_screen_path)
{
    bool success = false;
    auto _ = new RenderServer(success, splash_screen_path);

    if (!success)
    	return false;

    s_instance->m_dispatcher = std::make_shared<Dispatcher<RenderServerEvents>>();
    s_instance->m_screenResizedEvent = std::make_shared<RenderEvent>();

    return true;
}

void RenderServer::Destroy()
{
    if (s_instance)
    {
        delete s_instance;
        s_instance = nullptr;
    }
    else
    {
    	LOG_WARNING("Render Server has already been shutdown! Did you mean to call destroy?");
    }
}

void RenderServer::WaitIdle()
{
    VkResult result = vkDeviceWaitIdle(static_cast<VkDevice>(s_instance->m_logicalDevice));
    if (result != VK_SUCCESS)
        LOG_ERROR("vkDeviceWaitIdle failed: " + vk::to_string((vk::Result)result));
}

GPUHandle RenderServer::GetInstance()
{
    return s_instance->m_instance;
}

std::shared_ptr<Dispatcher<RenderServerEvents>> RenderServer::GetDispatcher()
{
    return s_instance->m_dispatcher;
}

std::shared_ptr<RenderEvent> RenderServer::GetRenderEvent()
{
    return s_instance->m_screenResizedEvent;
}
void RenderServer::TriggerResizeEvent()
{
    if (!s_instance->m_resizeEventTriggered)
    {
        s_instance->m_dispatcher->TriggerEvent(*s_instance->m_screenResizedEvent);
        s_instance->m_resizeEventTriggered = false;
    }
    else
    {
        s_instance->m_resizeEventTriggered = true;
    }
   
}

#if defined(XR_RENDERING)
shared_ptr<XRServer> RenderServer::GetXRServer()
{
    return s_instance->m_xrServer;
}

shared_ptr<Swapchain> RenderServer::GetSwapchain()
{
    return s_instance->m_swapchain;
}

RenderServer* RenderServer::GetServer()
{
    return s_instance;
}

shared_ptr<Texture> RenderServer::GetRenderPassOutput()
{
    return s_instance->m_renderPass->GetImage(0);
}

#endif

GPUHandle RenderServer::GetDevice()
{
    return s_instance->m_logicalDevice;
}

GPUHandle RenderServer::GetPhysicalDevice()
{
    return s_instance->m_physicalDevice;
}

RenderServer::QueueFamilies RenderServer::GetQueueFamilyIndices()
{
    return s_instance->m_queueFamilyIndices;
}

GPUHandle RenderServer::GetSurface()
{
    return s_instance->m_surface;
}

uint32_t RenderServer::GetFramesInFlight()
{
    return s_instance->m_framesInFlight;
}

GPUHandle RenderServer::GetGraphicsQueue()
{
    return s_instance->m_graphicsQueue;
}

GPUHandle RenderServer::GetDescriptorPool()
{
    return s_instance->m_descriptorPool;
}

GPUHandle RenderServer::GetSceneDescriptorSetLayout()
{
    return s_instance->m_sceneDescriptorSetLayout;
}

GPUHandle RenderServer::GetObjectDescriptorSetLayout()
{
    return s_instance->m_objectDescriptorSetLayout;
}

GPUHandle RenderServer::GetCommandPool()
{
    return s_instance->m_commandPool;
}

GPUHandle RenderServer::GetPipelineLayout()
{
    return s_instance->m_currentPipelineLayout;
}

GPUHandle RenderServer::GetRenderPass()
{
    return s_instance->m_renderPass->GetHandle();
}

shared_ptr<Mesh> RenderServer::GetQuadMesh()
{
    return s_instance->m_quadMesh;
}

shared_ptr<Shader> RenderServer::GetTextureShader()
{
    return s_instance->m_textureShader;
}

Renderable RenderServer::GetGizmo()
{
    Renderable r;
    r.m_material = s_instance->m_gizmoMaterial;
    r.m_mesh = s_instance->m_gizmoMesh;
    return r;
}

std::shared_ptr<Shader> PEngine::RenderServer::GetSkyboxShader()
{
    return s_instance->m_skyboxShader;
}

std::shared_ptr<Mesh> PEngine::RenderServer::GetSkyboxCube()
{
    return s_instance->m_skyboxCube;
}

void RenderServer::SetPipelineLayout(GPUHandle pipelineLayout)
{
    s_instance->m_currentPipelineLayout = pipelineLayout;
}

bool RenderServer::ShouldWindowClose()
{
#if !defined(XR_RENDERING)
    return glfwWindowShouldClose(static_cast<GLFWwindow*>(s_instance->m_window));
#else
    return false;
#endif
}

GPUHandle RenderServer::GetWindow()
{
    return s_instance->m_window;
}

glm::u32vec2 RenderServer::GetWindowSize()
{
    return s_instance->m_swapchain->GetExtent();
}

void RenderServer::SetWindowTitle(std::string title)
{
#if !defined(XR_RENDERING)
    glfwSetWindowTitle(static_cast<GLFWwindow*>(s_instance->m_window), title.c_str());
#endif
}

bool RenderServer::GetVsyncEnabled()
{
    return s_instance->m_swapchain->GetVsync();
}

void RenderServer::SetVsyncEnabled(bool enabled)
{
    s_instance->wantsVsyncUpdate = true;
    s_instance->wantsVsync = enabled;
}

bool RenderServer::GetFullscreen()
{
    return s_instance->wantsFullscreen;
}

void RenderServer::SetFullscreen(bool enabled)
{
    s_instance->wantsFullscreenUpdate = true;
    s_instance->wantsFullscreen = enabled;
}

bool RenderServer::GetDrawWireframe()
{
    return s_instance->m_wireframeDrawMode;
}

void RenderServer::SetDrawWireframe(bool wireframe)
{
    s_instance->m_wireframeDrawMode = wireframe;
}

void RenderServer::SetVsyncEnabledInternal(bool enabled)
{
    wantsVsyncUpdate = false;
    if (enabled != m_swapchain->GetVsync())
    {
        this_thread::sleep_for(chrono::milliseconds(100));
        m_swapchain->EnableVsync(enabled);
#if !defined(XR_RENDERING)
        m_finalRenderPass->Resize(GetWindowSize());
#endif
    }
}

void RenderServer::SetFullscreenInternal(bool enabled)
{
#if !defined(XR_RENDERING)
    wantsFullscreenUpdate = false;
    RenderServer::WaitIdle();
    glfwWaitEvents();

    Engine::GetInstance()->m_needsReinitInput = true;

    ImGui_ImplVulkan_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    m_finalRenderPass.reset();
    m_swapchain.reset();
    glfwDestroyWindow(static_cast<GLFWwindow*>(m_window));
    vkDestroySurfaceKHR(static_cast<VkInstance>(m_instance), static_cast<VkSurfaceKHR>(m_surface), nullptr);

    CreateGLFWWindow(enabled);

    int windowX;
    int windowY;
    glfwGetFramebufferSize(static_cast<GLFWwindow*>(m_window), &windowX, &windowY);
    const SwapchainSupportInfo supportInfo = GetSwapchainSupportInfo(static_cast<VkPhysicalDevice>(m_physicalDevice), static_cast<VkSurfaceKHR>(m_surface));
    uint32_t imageCount = supportInfo.m_surfaceCapabilities.minImageCount + 1;
    if (supportInfo.m_surfaceCapabilities.maxImageCount > 0)
        imageCount = std::min(imageCount, supportInfo.m_surfaceCapabilities.maxImageCount);
    VkSurfaceFormatKHR surfaceFormat = GetIdealSurfaceFormat(supportInfo);
    m_swapchain = shared_ptr<Swapchain>(new Swapchain(GetIdealExtent(supportInfo, windowX, windowY), imageCount, Swapchain::GetSwapchainImageFormat(), surfaceFormat.colorSpace));

    m_renderPass = make_shared<RenderPass>(m_swapchain->GetExtent());
    m_finalRenderPass = make_shared<RenderPass>(m_swapchain);
    UpdatePostProcessTextures();

    InitImGui();

    glfwShowWindow(static_cast<GLFWwindow*>(m_window));
#endif
}

void RenderServer::RenderFrame()
{
    static size_t frameIndex = 0;
   
#if !defined(XR_RENDERING)
    if (glfwGetWindowAttrib(static_cast<GLFWwindow*>(s_instance->m_window), GLFW_ICONIFIED)
        || !glfwGetWindowAttrib(static_cast<GLFWwindow*>(s_instance->m_window), GLFW_VISIBLE))
        return;
#else
    s_instance->m_xrServer->Poll();
#endif
    if (s_instance->wantsFullscreenUpdate)
        s_instance->SetFullscreenInternal(s_instance->wantsFullscreen);
    if (s_instance->wantsVsyncUpdate)
        s_instance->SetVsyncEnabledInternal(s_instance->wantsVsync);

#if !defined(XR_RENDERING)
    int new_window_width;
    int new_window_height;
    glfwGetFramebufferSize(static_cast<GLFWwindow*>(s_instance->m_window), &new_window_width, &new_window_height);
    glm::u32vec2 current_extent = s_instance->m_swapchain->GetExtent();
    glm::u32vec2 new_extent = { static_cast<uint32_t>(new_window_width), static_cast<uint32_t>(new_window_height) };
    if (current_extent.x != new_extent.x
        || current_extent.y != new_extent.y)
    {
        RenderServer::WaitIdle();
        s_instance->m_swapchain->Resize(new_extent);
        s_instance->m_renderPass->Resize(new_extent);
        s_instance->m_finalRenderPass->Resize(new_extent);

        s_instance->UpdatePostProcessTextures();
    }
#endif

    ++frameIndex;

#if defined(XR_RENDERING)
    s_instance->m_xrServer->RenderFrame();
#else
    // draw vulkan
    VkResult result;
    result = vkWaitForFences(static_cast<VkDevice>(s_instance->m_logicalDevice), 1,
        reinterpret_cast<VkFence*>(&s_instance->m_inFlightFences[frameIndex % s_instance->m_framesInFlight]), VK_TRUE, 100000000);
    if (result != VK_SUCCESS)
    {
        LOG_WARNING("vkWaitForFences failed: " + vk::to_string((vk::Result)result));
        for (size_t i = 0; i < s_instance->m_imageAvailableSemaphores.size(); ++i)
        {
            vkDestroySemaphore(static_cast<VkDevice>(s_instance->m_logicalDevice), static_cast<VkSemaphore>(s_instance->m_imageAvailableSemaphores[i]), nullptr);
            vkDestroySemaphore(static_cast<VkDevice>(s_instance->m_logicalDevice), static_cast<VkSemaphore>(s_instance->m_renderFinishedSemaphores[i]), nullptr);
            vkDestroyFence(static_cast<VkDevice>(s_instance->m_logicalDevice), static_cast<VkFence>(s_instance->m_inFlightFences[i]), nullptr);
        }
        s_instance->InitSyncObjects();
        return;
    }
    vkResetFences(static_cast<VkDevice>(s_instance->m_logicalDevice), 1,
        reinterpret_cast<VkFence*>(&s_instance->m_inFlightFences[frameIndex % s_instance->m_framesInFlight]));

    uint32_t imageIndex;
    result = vkAcquireNextImageKHR(static_cast<VkDevice>(s_instance->m_logicalDevice),
        static_cast<VkSwapchainKHR>(s_instance->m_swapchain->GetSwapchain()), UINT64_MAX,
        static_cast<VkSemaphore>(s_instance->m_imageAvailableSemaphores[frameIndex % s_instance->m_framesInFlight]), VK_NULL_HANDLE, &imageIndex);
    if (result != VK_SUCCESS)
    {
        LOG_WARNING("vkAcquireNextImageKHR failed: " + vk::to_string((vk::Result)result));
        

        RenderServer::WaitIdle();
        s_instance->m_swapchain->Resize(new_extent);
        s_instance->m_renderPass->Resize(new_extent);
        s_instance->m_finalRenderPass->Resize(new_extent);
        s_instance->UpdatePostProcessTextures();

        return;
    }


    VkCommandBuffer cmdBuf = static_cast<VkCommandBuffer>(s_instance->m_commandBuffers[imageIndex]);
    s_instance->RecordRenderCommands(cmdBuf, imageIndex);

    VkSubmitInfo submitInfo{ };
    submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    const VkSemaphore waitSemaphores[] = { static_cast<VkSemaphore>(s_instance->m_imageAvailableSemaphores[frameIndex % s_instance->m_framesInFlight]) };
    constexpr VkPipelineStageFlags waitStages[] = { VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT };
    const VkSemaphore signalSemaphores[] = { static_cast<VkSemaphore>(s_instance->m_renderFinishedSemaphores[imageIndex]) };
    submitInfo.waitSemaphoreCount = 1;
    submitInfo.pWaitSemaphores = waitSemaphores;
    submitInfo.pWaitDstStageMask = waitStages;
    submitInfo.commandBufferCount = 1;
    submitInfo.pCommandBuffers = &cmdBuf;
    submitInfo.signalSemaphoreCount = 1;
    submitInfo.pSignalSemaphores = signalSemaphores;
    result = vkQueueSubmit(static_cast<VkQueue>(s_instance->m_graphicsQueue), 1, &submitInfo,
        reinterpret_cast<VkFence>(s_instance->m_inFlightFences[frameIndex % s_instance->m_framesInFlight]));
    if (result != VK_SUCCESS)
    {
        LOG_WARNING("vkQueueSubmit failed: " + vk::to_string(static_cast<vk::Result>(result)));
        return;
    }

    VkPresentInfoKHR presentInfo{ };
    presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
    presentInfo.waitSemaphoreCount = 1;
    presentInfo.pWaitSemaphores = signalSemaphores;
    const VkSwapchainKHR swapchains[] = { static_cast<VkSwapchainKHR>(s_instance->m_swapchain->GetSwapchain()) };
    presentInfo.swapchainCount = 1;
    presentInfo.pSwapchains = swapchains;
    presentInfo.pImageIndices = &imageIndex;
    result = vkQueuePresentKHR(static_cast<VkQueue>(s_instance->m_presentQueue), &presentInfo);
    if (result != VK_SUCCESS)
    {
        LOG_WARNING("vkQueuePresentKHR failed: " + vk::to_string(static_cast<vk::Result>(result)));
        return;
    }
#endif
}

RenderServer::RenderServer(bool& initSuccess, const std::string& splash_screen_path)
{
    s_instance = this;

#if !defined(XR_RENDERING)
    glfwInit();
#endif
    if (!InitRenderer())
        return;

    m_renderPass = make_shared<RenderPass>(m_swapchain->GetExtent());
#if defined(XR_RENDERING)
    m_xrServer->FinishSetup();
#else
    m_finalRenderPass = make_shared<RenderPass>(m_swapchain);
#endif
    m_quadMesh = make_shared<Mesh>(vector<Mesh::Vertex>{
                        { { -1, -1, 0, 1 }, { 1, 1, 1, 0 }, {}, {}, { 0, 0 } },
                        { {  1, -1, 0, 1 }, { 1, 1, 1, 0 }, {}, {}, { 1, 0 } },
                        { { -1,  1, 0, 1 }, { 1, 1, 1, 0 }, {}, {}, { 0, 1 } },
                        { {  1,  1, 0, 1 }, { 1, 1, 1, 0 }, {}, {}, { 1, 1 } }
        }, vector<uint16_t>{ 0, 3, 1, 0, 2, 3 });

    m_textureShader = make_shared<Shader>("res://shaders/simple_texture", sizeof(glm::vec4) + sizeof(uint32_t), 1);
    m_defaultShader = make_shared<Shader>("res://shaders/test_shader", sizeof(glm::vec3), 0);
    auto important_texture = Texture::LoadImage("res://textures/my_heart_and_soul.jpg");
    if (!important_texture)
        LOG_CRITICAL("Fatal error! Failed to load engine core resources.");
    m_defaultMaterial = make_shared<Material>(m_defaultShader, false, false, true, true);
#if !defined(XR_RENDERING)
    m_postProcessMaterial = make_shared<Material>(
        make_shared<Shader>("res://shaders/postprocess", sizeof(glm::vec3), 2),
        false, false, false, false,
        m_finalRenderPass);
    m_postProcessMaterial->GetUniforms()->SetTexture(2, Texture::LoadImage("res://textures/crt.jpg"));
#endif
    UpdatePostProcessTextures();
    m_gizmoMaterial = make_shared<Material>(make_shared<Shader>("res://shaders/gizmo", sizeof(glm::vec4), 0),
        true, false, true, false);
    m_gizmoMesh = Mesh::LoadOBJ("res://models/axes_gizmo.obj");
    m_skyboxShader = make_shared<Shader>("res://shaders/skybox", sizeof(glm::vec4), 1);
    m_skyboxCube = Mesh::LoadOBJ("res://models/skybox.obj");

    m_postProcessUniforms = make_shared<UniformBuffer>(0, GetSceneDescriptorSetLayout(), sizeof(SceneUniforms));
    SceneUniforms uniforms;
    uniforms.m_viewToClip = glm::mat4(1);
    uniforms.m_worldToView = glm::mat4(1);
    memcpy(m_postProcessUniforms->GetBuffer(), &uniforms, sizeof(SceneUniforms));
    m_splashMaterial = make_shared<Material>(
        m_textureShader,
        false, false, false, false);
    m_splashUniforms = make_shared<UniformBuffer>(1, GetObjectDescriptorSetLayout(), sizeof(ObjectUniforms));
    std::shared_ptr<Texture> splash;
    if (splash_screen_path.empty())
        splash = Texture::LoadImage("res://textures/splash_screen.png");
    else
        splash = Texture::LoadImage(splash_screen_path);
    splash->SetRepeat(false);
    m_splashMaterial->GetUniforms()->SetTexture(1, splash);
    glm::vec4 colour_modulate = { 0.0f, 1, 1, 1 };
    memcpy(m_splashMaterial->GetUniforms()->GetBuffer(), &colour_modulate, sizeof(glm::vec4));
    ObjectUniforms uniforms2;
    uniforms2.m_modelToWorld = glm::mat4(1);
    memcpy(m_splashUniforms->GetBuffer(), &uniforms2, sizeof(ObjectUniforms));

    // initialise imgui
    InitImGui();

    LOG_SUCCESS("Initialised Graphics Server.");
#if !defined(XR_RENDERING)
    glfwShowWindow(static_cast<GLFWwindow*>(m_window));
#endif
    RenderFrame();
    initSuccess = true;
}

RenderServer::~RenderServer()
{
    RenderServer::WaitIdle();

#if !defined(XR_RENDERING)
    ImGui_ImplVulkan_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
#endif

    m_splashUniforms.reset();
    m_postProcessUniforms.reset();
    m_splashMaterial.reset();
    m_skyboxShader.reset();
    m_skyboxCube.reset();
    m_gizmoMaterial.reset();
    m_gizmoMesh.reset();
    m_textureShader.reset();
    m_defaultMaterial.reset();
    m_defaultShader.reset();
    m_quadMesh.reset();
#if !defined(XR_RENDERING)
    m_postProcessMaterial.reset();
    m_finalRenderPass.reset();
#endif
    m_renderPass.reset();

    for (size_t i = 0; i < m_imageAvailableSemaphores.size(); ++i)
    {
        vkDestroySemaphore(static_cast<VkDevice>(m_logicalDevice), static_cast<VkSemaphore>(m_imageAvailableSemaphores[i]), nullptr);
        vkDestroySemaphore(static_cast<VkDevice>(m_logicalDevice), static_cast<VkSemaphore>(m_renderFinishedSemaphores[i]), nullptr);
        vkDestroyFence(static_cast<VkDevice>(m_logicalDevice), static_cast<VkFence>(m_inFlightFences[i]), nullptr);
    }

    vkDestroyCommandPool(static_cast<VkDevice>(m_logicalDevice), static_cast<VkCommandPool>(m_commandPool), nullptr);

    vkDestroyDescriptorPool(static_cast<VkDevice>(m_logicalDevice), static_cast<VkDescriptorPool>(m_descriptorPool), nullptr);
    vkDestroyDescriptorSetLayout(static_cast<VkDevice>(m_logicalDevice), static_cast<VkDescriptorSetLayout>(m_sceneDescriptorSetLayout), nullptr);
    vkDestroyDescriptorSetLayout(static_cast<VkDevice>(m_logicalDevice), static_cast<VkDescriptorSetLayout>(m_objectDescriptorSetLayout), nullptr);

    m_swapchain.reset();

    vkDestroyDevice(static_cast<VkDevice>(m_logicalDevice), nullptr);
    vkDestroySurfaceKHR(static_cast<VkInstance>(m_instance), static_cast<VkSurfaceKHR>(m_surface), nullptr);
    vkDestroyInstance(static_cast<VkInstance>(m_instance), nullptr);

#if defined(XR_RENDERING)
    m_xrServer.reset();
#endif

    LOG_SUCCESS("Render Server Has Been Destroyed. Mission success.");
}

bool RenderServer::InitRenderer()
{
    // vulkan instance creation
#if defined(XR_RENDERING)
    m_xrServer = make_shared<XRServer>();
    m_xrServer->InitXRInstance();
#endif
    InitVulkanInstance();

    // window creation
    CreateGLFWWindow(false);

    // device creation
    InitDevice();

    // get framebuffer size info
#if !defined(XR_RENDERING)
    int windowX;
    int windowY;
    glfwGetFramebufferSize(static_cast<GLFWwindow*>(m_window), &windowX, &windowY);

    const SwapchainSupportInfo supportInfo = GetSwapchainSupportInfo(static_cast<VkPhysicalDevice>(m_physicalDevice), static_cast<VkSurfaceKHR>(m_surface));
    uint32_t imageCount = supportInfo.m_surfaceCapabilities.minImageCount + 1;
    if (supportInfo.m_surfaceCapabilities.maxImageCount > 0)
        imageCount = std::min(imageCount, supportInfo.m_surfaceCapabilities.maxImageCount);
    VkSurfaceFormatKHR surfaceFormat = GetIdealSurfaceFormat(supportInfo);
    m_swapchain = make_shared<Swapchain>(GetIdealExtent(supportInfo, windowX, windowY), imageCount, surfaceFormat.format, surfaceFormat.colorSpace);
    m_framesInFlight = m_swapchain->GetImageCount();
#else
    m_framesInFlight = 2;
#endif
    // create descriptor pool etc
    InitDescriptorPool();

    // create command pool
    InitCommandPool();

    // create sync objects
    InitSyncObjects();

#if defined(XR_RENDERING)
    // initialise XR
    m_xrServer->InitXRSession();
    if (!m_xrServer->InitViews())
        return false;
    m_swapchain = m_xrServer->CreateSwapchain();
#endif

    return true;
}

void RenderServer::InitVulkanInstance()
{
    // application info
    VkApplicationInfo appInfo{ };
    appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.pApplicationName = "placeholder-demo";
    appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
    appInfo.pEngineName = "placeholder-engine";
    appInfo.engineVersion = VK_MAKE_VERSION(0, 1, 0);
    appInfo.apiVersion = VK_API_VERSION_1_4;
    
    // use extensions required by GLFW
    VkInstanceCreateInfo createInfo{ };
    createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    createInfo.pApplicationInfo = &appInfo;
    uint32_t extensionCount = 0;
    vector<const char*> extensionsToEnable;
#if !defined(XR_RENDERING)
    auto glfwExtensions = glfwGetRequiredInstanceExtensions(&extensionCount);
    extensionsToEnable.resize(extensionCount);
    memcpy(extensionsToEnable.data(), glfwExtensions, extensionsToEnable.size() * sizeof(const char*));
#else
    vector<string> extensionsStrings = m_xrServer->GetInstanceExtensions();
    for (const auto& str : extensionsStrings)
        extensionsToEnable.push_back(str.c_str());
#endif
    createInfo.enabledExtensionCount = static_cast<uint32_t>(extensionsToEnable.size());
    createInfo.ppEnabledExtensionNames = extensionsToEnable.data();

    // apply validation layers for debug
    static const vector<const char*> requiredValidationLayers =
    {
#if defined(VK_DEBUG)
        "VK_LAYER_KHRONOS_validation"
#endif
    };
    uint32_t validationLayerCount;
    vkEnumerateInstanceLayerProperties(&validationLayerCount, nullptr);
    vector<VkLayerProperties> availableValidationLayers(validationLayerCount);
    vkEnumerateInstanceLayerProperties(&validationLayerCount, availableValidationLayers.data());
    // check if all the required validation layers exist
    set<string> requiredLayersUnmet(requiredValidationLayers.begin(), requiredValidationLayers.end());
    vector<const char*> enabledLayers;
    for (const VkLayerProperties& layer : availableValidationLayers)
    {
        if (requiredLayersUnmet.erase(layer.layerName))
            enabledLayers.push_back(layer.layerName);
    }
    if (!requiredLayersUnmet.empty())
        LOG_WARNING("validation layer not found: " + *(requiredLayersUnmet.begin()));
    createInfo.enabledLayerCount = static_cast<uint32_t>(enabledLayers.size());
    createInfo.ppEnabledLayerNames = enabledLayers.data();

    // create the vulkan instance
    VkResult result = vkCreateInstance(&createInfo, nullptr, reinterpret_cast<VkInstance*>(&m_instance));
    if (result != VK_SUCCESS)
        LOG_CRITICAL("vkCreateInstance failed! " + std::to_string(result));
}

void RenderServer::InitDevice()
{
    // list out physical devices which are vulkan-compatible
    uint32_t physicalDeviceCount = 0;
    vkEnumeratePhysicalDevices(static_cast<VkInstance>(m_instance), &physicalDeviceCount, nullptr);
    if (physicalDeviceCount == 0)
        LOG_CRITICAL("found no valid VkPhysicalDevice!");
    vector<VkPhysicalDevice> physicalDevices(physicalDeviceCount);
    vkEnumeratePhysicalDevices(static_cast<VkInstance>(m_instance), &physicalDeviceCount, physicalDevices.data());

    // score each device
    vector<const char*> requiredExtensions =
    {
        VK_KHR_SWAPCHAIN_EXTENSION_NAME
    };
#if !defined(XR_RENDERING)
    multimap<int, VkPhysicalDevice> deviceScores;
    for (const VkPhysicalDevice& testDevice : physicalDevices)
    {
        QueueFamilies queueFamilyIndices;
        VkPhysicalDeviceProperties properties;
        vkGetPhysicalDeviceProperties(testDevice, &properties);
        VkPhysicalDeviceFeatures features;
        vkGetPhysicalDeviceFeatures(testDevice, &features);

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
        auto [graphicsFamily, presentFamily] = GetQueueFamilies(testDevice, static_cast<VkSurfaceKHR>(m_surface));
        if (!graphicsFamily.has_value()
            || !presentFamily.has_value())
            score = 0;

        uint32_t extensionCount;
        vkEnumerateDeviceExtensionProperties(testDevice, nullptr, &extensionCount, nullptr);
        vector<VkExtensionProperties> availableExtensions(extensionCount);
        vkEnumerateDeviceExtensionProperties(testDevice, nullptr, &extensionCount, availableExtensions.data());
        set<string> requiredExtensionsUnmet(requiredExtensions.begin(), requiredExtensions.end());
        for (const auto& [extensionName, specVersion] : availableExtensions)
            requiredExtensionsUnmet.erase(extensionName);
        if (!requiredExtensionsUnmet.empty())
            score = 0;

        if (score != 0)
        {
            auto swapchainInfo = GetSwapchainSupportInfo(testDevice, static_cast<VkSurfaceKHR>(m_surface));
            if (swapchainInfo.m_surfaceFormats.empty() || swapchainInfo.m_presentModes.empty())
                score = 0;
        }

        deviceScores.insert({ score, testDevice });
    }
    // check if any of the devices were suitable and use the best one
    if (deviceScores.rbegin()->first > 0)
        m_physicalDevice = deviceScores.rbegin()->second;
    else
        LOG_CRITICAL("unable to find suitable VkPhysicalDevice!");
    VkPhysicalDeviceProperties properties;
    vkGetPhysicalDeviceProperties(static_cast<VkPhysicalDevice>(m_physicalDevice), &properties);
#else
    VkPhysicalDevice physicalDeviceFromXR = static_cast<VkPhysicalDevice>(m_xrServer->GetPhysicalDeviceForXR());
    auto physicalDeviceFromXR_it = std::find(physicalDevices.begin(), physicalDevices.end(), physicalDeviceFromXR);
    if (physicalDeviceFromXR_it != physicalDevices.end())
        m_physicalDevice = *physicalDeviceFromXR_it;
    else
    {
        LOG_ERROR("Failed to find PhysicalDevice for OpenXR.");
        m_physicalDevice = physicalDevices[0];
    }
#endif
    // create queues
    m_queueFamilyIndices = GetQueueFamilies(static_cast<VkPhysicalDevice>(m_physicalDevice), static_cast<VkSurfaceKHR>(m_surface));
    vector<VkDeviceQueueCreateInfo> queueCreateInfos;
    set<uint32_t> uniqueQueueFamilies = { m_queueFamilyIndices.m_graphicsFamily.value()
#if !defined(XR_RENDERING)
        , m_queueFamilyIndices.m_presentFamily.value()
#endif
    };
    float queuePriority = 1.0f;
    for (uint32_t family : uniqueQueueFamilies)
    {
        VkDeviceQueueCreateInfo queueCreateInfo{ };
        queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
        queueCreateInfo.queueFamilyIndex = family;
        queueCreateInfo.queueCount = 1;
        queueCreateInfo.pQueuePriorities = &queuePriority;
        queueCreateInfos.push_back(queueCreateInfo);
    }

    VkPhysicalDeviceFeatures features{ };
    features.fillModeNonSolid = VK_TRUE;
    features.samplerAnisotropy = VK_TRUE;
    features.independentBlend = VK_TRUE;

#if defined(XR_RENDERING)
    vector<string> deviceExtensionStrings = m_xrServer->GetDeviceExtensions();
    for (const auto& str : deviceExtensionStrings)
        requiredExtensions.push_back(str.c_str());
#endif
    // actually create the logical device
    VkDeviceCreateInfo deviceCreateInfo{ };
    deviceCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    deviceCreateInfo.pQueueCreateInfos = queueCreateInfos.data();
    deviceCreateInfo.queueCreateInfoCount = static_cast<uint32_t>(queueCreateInfos.size());
    deviceCreateInfo.pEnabledFeatures = &features;
    deviceCreateInfo.ppEnabledExtensionNames = requiredExtensions.data();
    deviceCreateInfo.enabledExtensionCount = static_cast<uint32_t>(requiredExtensions.size());

    if (vkCreateDevice(static_cast<VkPhysicalDevice>(m_physicalDevice), &deviceCreateInfo, nullptr, reinterpret_cast<VkDevice*>(&m_logicalDevice)) != VK_SUCCESS)
        LOG_CRITICAL("vkCreateDevice failed!");

    // extract queues
    vkGetDeviceQueue(static_cast<VkDevice>(m_logicalDevice), m_queueFamilyIndices.m_graphicsFamily.value(), 0, reinterpret_cast<VkQueue*>(&m_graphicsQueue));
#if !defined(XR_RENDERING)
    vkGetDeviceQueue(static_cast<VkDevice>(m_logicalDevice), m_queueFamilyIndices.m_presentFamily.value(), 0, reinterpret_cast<VkQueue*>(&m_presentQueue));
#endif
}

void RenderServer::InitDescriptorPool()
{
    array<VkDescriptorPoolSize, 2> descriptorPoolSizes;
    descriptorPoolSizes[0].type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    descriptorPoolSizes[0].descriptorCount = static_cast<uint32_t>(4096);
    descriptorPoolSizes[1].type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    descriptorPoolSizes[1].descriptorCount = static_cast<uint32_t>(4096);
    VkDescriptorPoolCreateInfo descriptorPoolCreateInfo{ };
    descriptorPoolCreateInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    descriptorPoolCreateInfo.poolSizeCount = static_cast<uint32_t>(descriptorPoolSizes.size());
    descriptorPoolCreateInfo.pPoolSizes = descriptorPoolSizes.data();
    descriptorPoolCreateInfo.flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT;
    descriptorPoolCreateInfo.maxSets = static_cast<uint32_t>(8192);

    if (vkCreateDescriptorPool(static_cast<VkDevice>(m_logicalDevice), &descriptorPoolCreateInfo, nullptr, reinterpret_cast<VkDescriptorPool*>(&m_descriptorPool)) != VK_SUCCESS)
        LOG_CRITICAL("vkCreateDescriptorPool failed!");

    VkDescriptorSetLayoutBinding uniformLayoutBinding{ };
    uniformLayoutBinding.binding = 0;
    uniformLayoutBinding.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    uniformLayoutBinding.descriptorCount = 1;
    uniformLayoutBinding.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;

    VkDescriptorSetLayoutCreateInfo layoutCreateInfo{ };
    layoutCreateInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    layoutCreateInfo.bindingCount = 1;
    layoutCreateInfo.pBindings = &uniformLayoutBinding;

    if (vkCreateDescriptorSetLayout(static_cast<VkDevice>(m_logicalDevice), &layoutCreateInfo, nullptr, reinterpret_cast<VkDescriptorSetLayout*>(&m_sceneDescriptorSetLayout)) != VK_SUCCESS)
        LOG_CRITICAL("vkCreateDescriptorSetLayout failed!");

    if (vkCreateDescriptorSetLayout(static_cast<VkDevice>(m_logicalDevice), &layoutCreateInfo, nullptr, reinterpret_cast<VkDescriptorSetLayout*>(&m_objectDescriptorSetLayout)) != VK_SUCCESS)
        LOG_CRITICAL("vkCreateDescriptorSetLayout failed!");
}

void RenderServer::InitCommandPool()
{
    auto [graphicsFamily, presentFamily] = GetQueueFamilies(static_cast<VkPhysicalDevice>(m_physicalDevice), static_cast<VkSurfaceKHR>(m_surface));

    VkCommandPoolCreateInfo poolCreateInfo{ };
    poolCreateInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    poolCreateInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    poolCreateInfo.queueFamilyIndex = graphicsFamily.value();

    if (vkCreateCommandPool(static_cast<VkDevice>(m_logicalDevice), &poolCreateInfo, nullptr, reinterpret_cast<VkCommandPool*>(&m_commandPool)) != VK_SUCCESS)
        LOG_CRITICAL("vkCreateCommandPool failed!");

    for (uint32_t i = 0; i < static_cast<uint32_t>(m_framesInFlight); ++i)
    {
        VkCommandBufferAllocateInfo bufferAllocateInfo{ };
        bufferAllocateInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        bufferAllocateInfo.commandPool = static_cast<VkCommandPool>(m_commandPool);
        bufferAllocateInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        bufferAllocateInfo.commandBufferCount = 1;

        VkCommandBuffer buffer;
        if (vkAllocateCommandBuffers(static_cast<VkDevice>(m_logicalDevice), &bufferAllocateInfo, &buffer) != VK_SUCCESS)
            LOG_CRITICAL("vkAllocateCommandBuffers failed!");
        m_commandBuffers.push_back(buffer);
    }
}

void RenderServer::InitSyncObjects()
{
#if !defined(XR_RENDERING)
    VkSemaphoreCreateInfo semaphoreCreateInfo{ };
    semaphoreCreateInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
    VkFenceCreateInfo fenceCreateInfo{ };
    fenceCreateInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    fenceCreateInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

    m_imageAvailableSemaphores.resize(m_framesInFlight);
    m_renderFinishedSemaphores.resize(m_framesInFlight);
    m_inFlightFences.resize(m_framesInFlight);

    for (uint32_t i = 0; i < m_framesInFlight; ++i)
    {
        if (vkCreateSemaphore(static_cast<VkDevice>(m_logicalDevice), &semaphoreCreateInfo, nullptr, reinterpret_cast<VkSemaphore*>(&m_imageAvailableSemaphores[i])) != VK_SUCCESS ||
            vkCreateSemaphore(static_cast<VkDevice>(m_logicalDevice), &semaphoreCreateInfo, nullptr, reinterpret_cast<VkSemaphore*>(&m_renderFinishedSemaphores[i])) != VK_SUCCESS ||
            vkCreateFence(static_cast<VkDevice>(m_logicalDevice), &fenceCreateInfo, nullptr, reinterpret_cast<VkFence*>(&m_inFlightFences[i])) != VK_SUCCESS)
            LOG_CRITICAL("vkCreateSemaphore failed!");
    }
#endif
}

void RenderServer::CreateGLFWWindow(bool fullscreen)
{
#if !defined(XR_RENDERING)
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);
    glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);
    GLFWmonitor* monitor = nullptr;
    int monitorXPos = 0;
    int monitorYPos = 0;
    int monitorXSize = 1024;
    int monitorYSize = 1024;
    if (fullscreen)
    {
        monitor = glfwGetPrimaryMonitor();
        glfwGetMonitorWorkarea(monitor, &monitorXPos, &monitorYPos, &monitorXSize, &monitorYSize);
    }
    m_window = glfwCreateWindow(monitorXSize, monitorYSize, "placeholder-engine", monitor, nullptr);
    if (glfwCreateWindowSurface(static_cast<VkInstance>(m_instance),
        static_cast<GLFWwindow*>(m_window), nullptr,
        reinterpret_cast<VkSurfaceKHR*>(&m_surface)) != VK_SUCCESS)
        LOG_CRITICAL("glfwCreateWindowSurface failed!");
#endif
}

void RenderServer::InitImGui()
{
#if !defined(XR_RENDERING)
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    ImGui_ImplGlfw_InitForVulkan(static_cast<GLFWwindow*>(m_window), false);
    ImGui_ImplVulkan_InitInfo init_info{ };
    init_info.ApiVersion = VK_API_VERSION_1_4;
    init_info.Instance = static_cast<VkInstance>(m_instance);
    init_info.PhysicalDevice = static_cast<VkPhysicalDevice>(m_physicalDevice);
    init_info.Device = static_cast<VkDevice>(m_logicalDevice);
    init_info.QueueFamily = GetQueueFamilies(static_cast<VkPhysicalDevice>(m_physicalDevice), static_cast<VkSurfaceKHR>(m_surface)).m_graphicsFamily.value();
    init_info.Queue = static_cast<VkQueue>(m_graphicsQueue);
    init_info.PipelineCache = VK_NULL_HANDLE;
    init_info.DescriptorPool = static_cast<VkDescriptorPool>(m_descriptorPool);
    init_info.MinImageCount = m_framesInFlight;
    init_info.ImageCount = m_framesInFlight;
    init_info.Allocator = nullptr;
    init_info.PipelineInfoMain.RenderPass = static_cast<VkRenderPass>(m_finalRenderPass->GetHandle());
    init_info.PipelineInfoMain.Subpass = 0;
    init_info.PipelineInfoMain.MSAASamples = VK_SAMPLE_COUNT_1_BIT;
    ImGui_ImplVulkan_Init(&init_info);
#endif
}

void RenderServer::UpdatePostProcessTextures()
{
#if !defined(XR_RENDERING)
    m_postProcessMaterial->GetUniforms()->SetTexture(1, m_renderPass->GetImage(0));
    m_renderPass->GetImage(0)->SetRepeat(false);
#endif
}

void RenderServer::RecordRenderCommands(GPUHandle commandBuffer, uint32_t frameIndex) const
{
    vkResetCommandBuffer(static_cast<VkCommandBuffer>(commandBuffer), 0);
    VkCommandBufferBeginInfo cmdBufferBeginInfo{ };
    cmdBufferBeginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    if (vkBeginCommandBuffer(static_cast<VkCommandBuffer>(commandBuffer), &cmdBufferBeginInfo) != VK_SUCCESS)
        LOG_CRITICAL("vkBeginCommandBuffer failed!");

    m_renderPass->Begin(commandBuffer, frameIndex);

    m_defaultMaterial->Bind(commandBuffer, frameIndex);

    shared_ptr<Scene> scene = Engine::GetCurrentScene();
    if (scene)
        scene->Draw(commandBuffer, frameIndex);
    else
    {
        m_splashMaterial->Bind(commandBuffer, frameIndex);
        m_postProcessUniforms->Bind(commandBuffer, frameIndex);
        m_splashUniforms->Bind(commandBuffer, frameIndex);
        m_quadMesh->Draw(commandBuffer, frameIndex);
    }

    vkCmdEndRenderPass(static_cast<VkCommandBuffer>(commandBuffer));
    
#if !defined(XR_RENDERING)
    m_finalRenderPass->Begin(commandBuffer, frameIndex);

    m_postProcessMaterial->Bind(commandBuffer, frameIndex);
    m_postProcessUniforms->Bind(commandBuffer, frameIndex);
    m_splashUniforms->Bind(commandBuffer, frameIndex);
    m_quadMesh->Draw(commandBuffer, frameIndex);

    ImDrawData* draw_data = ImGui::GetDrawData();
    if (draw_data) ImGui_ImplVulkan_RenderDrawData(draw_data, static_cast<VkCommandBuffer>(commandBuffer));
    
    vkCmdEndRenderPass(static_cast<VkCommandBuffer>(commandBuffer));
    if (vkEndCommandBuffer(static_cast<VkCommandBuffer>(commandBuffer)) != VK_SUCCESS)
        LOG_CRITICAL("vkEndCommandBuffer failed!");
#endif
}

void Renderable::BindAndDraw(GPUHandle commandBuffer, uint32_t frameIndex) const
{
    if (!m_material || !m_mesh)
        return;
    m_material->Bind(commandBuffer, frameIndex);
    m_mesh->Draw(commandBuffer, frameIndex);
}

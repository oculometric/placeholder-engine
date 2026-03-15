#if defined(XR_RENDERING)

#include <xr_graphics.h>
#include <graphics.h>
#include <logger.h>
#include <graphics.h>
#include <engine.h>
#include <thread>
#include "xr_helper.h"

using namespace PEngine;
using namespace std;

#if defined(VK_DEBUG)
static XrBool32 OpenXRMessageCallbackFunction(XrDebugUtilsMessageSeverityFlagsEXT messageSeverity, XrDebugUtilsMessageTypeFlagsEXT messageType, const XrDebugUtilsMessengerCallbackDataEXT *pCallbackData, void *pUserData)
{
    string message = "[ VALIDATION ]: " + string(pCallbackData->message);
    switch (messageSeverity)
    {
    case XR_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT:
        LOG_SUCCESS(message); break;
    case XR_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT:
        LOG_SUCCESS(message); break;
    case XR_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT:
        LOG_WARNING(message); break;
    case XR_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT:
        LOG_ERROR(message); break;
    }
    return true;
}
#endif

void XRServer::InitXRInstance()
{
    // application info
    XrApplicationInfo appInfo{ };
    strncpy(appInfo.applicationName, "placeholder-demo", XR_MAX_APPLICATION_NAME_SIZE);
    appInfo.applicationVersion = 1;
    strncpy(appInfo.engineName, "placeholder-engine", XR_MAX_APPLICATION_NAME_SIZE);
    appInfo.engineVersion = 1;
    appInfo.apiVersion = XR_MAKE_VERSION(1, 0, 0);

    XrInstanceCreateInfo createInfo{ };
    createInfo.type = XR_TYPE_INSTANCE_CREATE_INFO;
    createInfo.applicationInfo = appInfo;
    uint32_t extensionCount = 0;
    vector<const char*> extensionsToEnable(extensionCount);
#if defined(VK_DEBUG)
    extensionsToEnable.push_back(XR_EXT_DEBUG_UTILS_EXTENSION_NAME);
#endif
    extensionsToEnable.push_back(XR_KHR_VULKAN_ENABLE_EXTENSION_NAME);
    createInfo.enabledExtensionCount = static_cast<uint32_t>(extensionsToEnable.size());
    createInfo.enabledExtensionNames = extensionsToEnable.data();

    // create the xr instance
    XrResult result = xrCreateInstance(&createInfo, reinterpret_cast<XrInstance*>(&m_xrInstance));
    while (result != XR_SUCCESS)
    {
        if (result == XR_ERROR_RUNTIME_FAILURE || result == XR_ERROR_RUNTIME_UNAVAILABLE)
        {
            LOG_WARNING("Failed to get create instance. Trying again in 500ms");
            std::this_thread::sleep_for(chrono::milliseconds(500));
            result = xrCreateInstance(&createInfo, reinterpret_cast<XrInstance*>(&m_xrInstance));
        }
        else
            LOG_CRITICAL("xrCreateInstance failed!");
    }

    // create XR debug messenger
#if defined(VK_DEBUG)
    XrDebugUtilsMessengerCreateInfoEXT debugUtilsMessengerCI{XR_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT};
    debugUtilsMessengerCI.messageSeverities = XR_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT | XR_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT | XR_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT | XR_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
    debugUtilsMessengerCI.messageTypes = XR_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT | XR_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT | XR_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT | XR_DEBUG_UTILS_MESSAGE_TYPE_CONFORMANCE_BIT_EXT;
    debugUtilsMessengerCI.userCallback = (PFN_xrDebugUtilsMessengerCallbackEXT)OpenXRMessageCallbackFunction;
    debugUtilsMessengerCI.userData = nullptr;

    XrDebugUtilsMessengerEXT debugUtilsMessenger{};
    PFN_xrCreateDebugUtilsMessengerEXT xrCreateDebugUtilsMessengerEXT;
    xrGetInstanceProcAddr(static_cast<XrInstance>(m_xrInstance), "xrCreateDebugUtilsMessengerEXT", (PFN_xrVoidFunction *)&xrCreateDebugUtilsMessengerEXT);

    xrCreateDebugUtilsMessengerEXT(static_cast<XrInstance>(m_xrInstance), &debugUtilsMessengerCI, reinterpret_cast<XrDebugUtilsMessengerEXT*>(&m_debugUtilsMessenger));
#endif

    // get a system id
    XrSystemGetInfo systemGI{ };
    systemGI.type = XR_TYPE_SYSTEM_GET_INFO;
    systemGI.formFactor = XR_FORM_FACTOR_HEAD_MOUNTED_DISPLAY;
    result = xrGetSystem(static_cast<XrInstance>(m_xrInstance), &systemGI, &m_systemID);
    while (result != XR_SUCCESS)
    {
        LOG_WARNING("Failed to get SystemID. Trying again in 500ms");
        std::this_thread::sleep_for(chrono::milliseconds(500));
        result = xrGetSystem(static_cast<XrInstance>(m_xrInstance), &systemGI, &m_systemID);
    }

    m_systemProperties.resize(1);
    if (xrGetSystemProperties(static_cast<XrInstance>(m_xrInstance), m_systemID, m_systemProperties.data()))
        LOG_CRITICAL("Failed to get SystemProperties.");
}

GPUHandle XRServer::GetPhysicalDeviceForXR()
{
    VkPhysicalDevice physicalDeviceFromXR;
    PFN_xrGetVulkanGraphicsDeviceKHR xrGetVulkanGraphicsDeviceKHR;
    xrGetInstanceProcAddr(static_cast<XrInstance>(m_xrInstance), "xrGetVulkanGraphicsDeviceKHR", (PFN_xrVoidFunction *)&xrGetVulkanGraphicsDeviceKHR);
    xrGetVulkanGraphicsDeviceKHR(static_cast<XrInstance>(m_xrInstance), m_systemID, static_cast<VkInstance>(RenderServer::GetInstance()), &physicalDeviceFromXR);
    return physicalDeviceFromXR;
}

vector<string> XRServer::GetInstanceExtensions()
{
    PFN_xrGetVulkanInstanceExtensionsKHR xrGetVulkanInstanceExtensionsKHR = 0;
    xrGetInstanceProcAddr(static_cast<XrInstance>(m_xrInstance), "xrGetVulkanInstanceExtensionsKHR", (PFN_xrVoidFunction *)&xrGetVulkanInstanceExtensionsKHR);

    uint32_t xrExtensionNamesSize = 0;
    xrGetVulkanInstanceExtensionsKHR(static_cast<XrInstance>(m_xrInstance), m_systemID, 0, &xrExtensionNamesSize, nullptr);
    vector<char> xrExtensionNames(xrExtensionNamesSize);
    xrGetVulkanInstanceExtensionsKHR(static_cast<XrInstance>(m_xrInstance), m_systemID, xrExtensionNamesSize, &xrExtensionNamesSize, xrExtensionNames.data());

    stringstream streamData(xrExtensionNames.data());
    vector<string> extensionsStrings;
    string extension;
    while (getline(streamData, extension, ' '))
        extensionsStrings.push_back(extension);
    return extensionsStrings;
}

vector<string> XRServer::GetDeviceExtensions()
{
    PFN_xrGetVulkanDeviceExtensionsKHR xrGetVulkanDeviceExtensionsKHR;
    xrGetInstanceProcAddr(static_cast<XrInstance>(m_xrInstance), "xrGetVulkanDeviceExtensionsKHR", (PFN_xrVoidFunction *)&xrGetVulkanDeviceExtensionsKHR);
    uint32_t xrDeviceExtensionNamesSize = 0;
    xrGetVulkanDeviceExtensionsKHR(static_cast<XrInstance>(m_xrInstance), m_systemID, 0, &xrDeviceExtensionNamesSize, nullptr);
    vector<char> deviceExtensionNames(xrDeviceExtensionNamesSize);
    xrGetVulkanDeviceExtensionsKHR(static_cast<XrInstance>(m_xrInstance), m_systemID, xrDeviceExtensionNamesSize, &xrDeviceExtensionNamesSize, deviceExtensionNames.data());
    
    stringstream deviceStreamData(deviceExtensionNames.data());
    vector<string> deviceExtensionStrings;
    string deviceExtension;
    while (std::getline(deviceStreamData, deviceExtension, ' '))
    {
        deviceExtensionStrings.push_back(deviceExtension);
    }
    return deviceExtensionStrings;
}

void XRServer::InitXRSession()
{
    XrSessionCreateInfo sessionCreateInfo{ };
    sessionCreateInfo.type = XR_TYPE_SESSION_CREATE_INFO;
    sessionCreateInfo.systemId = m_systemID;
    XrGraphicsBindingVulkanKHR graphicsBinding{ };
    graphicsBinding.type = XR_TYPE_GRAPHICS_BINDING_VULKAN_KHR;
    graphicsBinding.instance = static_cast<VkInstance>(RenderServer::GetInstance());
    graphicsBinding.physicalDevice = static_cast<VkPhysicalDevice>(RenderServer::GetPhysicalDevice());
    graphicsBinding.device = static_cast<VkDevice>(RenderServer::GetDevice());
    graphicsBinding.queueFamilyIndex = RenderServer::GetQueueFamilyIndices().m_graphicsFamily.value();
    graphicsBinding.queueIndex = 0;
    sessionCreateInfo.next = &graphicsBinding;

    PFN_xrGetVulkanGraphicsRequirementsKHR xrGetVulkanGraphicsRequirementsKHR;
    xrGetInstanceProcAddr(static_cast<XrInstance>(m_xrInstance), "xrGetVulkanGraphicsRequirementsKHR", (PFN_xrVoidFunction *)&xrGetVulkanGraphicsRequirementsKHR);
    
    XrGraphicsRequirementsVulkanKHR graphicsRequirements;
    xrGetVulkanGraphicsRequirementsKHR(static_cast<XrInstance>(m_xrInstance), m_systemID, &graphicsRequirements);

    if (xrCreateSession(static_cast<XrInstance>(m_xrInstance), &sessionCreateInfo, reinterpret_cast<XrSession*>(&m_xrSession)) != XR_SUCCESS)
        LOG_CRITICAL("Failed to create Session.");
}

bool XRServer::InitViews()
{
    uint32_t viewConfigurationCount = 0;
    xrEnumerateViewConfigurations(static_cast<XrInstance>(m_xrInstance), m_systemID, 0, &viewConfigurationCount, nullptr);
    vector<XrViewConfigurationType> viewConfigurations(viewConfigurationCount);
    xrEnumerateViewConfigurations(static_cast<XrInstance>(m_xrInstance), m_systemID, viewConfigurationCount, &viewConfigurationCount, viewConfigurations.data());
    constexpr XrViewConfigurationType viewConfig = XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO;

    if (std::find(viewConfigurations.begin(), viewConfigurations.end(), viewConfig) == viewConfigurations.end())
        LOG_CRITICAL("stereo headset rendering is not available.");

    uint32_t viewConfigurationViewCount = 0;
    xrEnumerateViewConfigurationViews(static_cast<XrInstance>(m_xrInstance), m_systemID, viewConfig, 0, &viewConfigurationViewCount, nullptr);
    m_viewConfigurationViews.resize(viewConfigurationViewCount, { XR_TYPE_VIEW_CONFIGURATION_VIEW });
    xrEnumerateViewConfigurationViews(static_cast<XrInstance>(m_xrInstance), m_systemID, viewConfig, viewConfigurationViewCount, &viewConfigurationViewCount, m_viewConfigurationViews.data());
    
    // run the session loop until the device is ready
    while (m_sessionState != XR_SESSION_STATE_READY)
    {
        Poll();
        if (isEnding())
            return false;
    }

    XrReferenceSpaceCreateInfo referenceSpaceCreate{ };
    referenceSpaceCreate.type = XR_TYPE_REFERENCE_SPACE_CREATE_INFO;
    referenceSpaceCreate.referenceSpaceType = XR_REFERENCE_SPACE_TYPE_LOCAL;
    referenceSpaceCreate.poseInReferenceSpace = { { 0.0f, 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f, 0.0f } };
    xrCreateReferenceSpace(static_cast<XrSession>(m_xrSession), &referenceSpaceCreate, reinterpret_cast<XrSpace*>(&m_referenceSpace));

    return true;
}

std::shared_ptr<Swapchain> XRServer::CreateSwapchain()
{
    VkFenceCreateInfo fenceCreateInfo{ };
    fenceCreateInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    fenceCreateInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;
    if (vkCreateFence(static_cast<VkDevice>(RenderServer::GetDevice()), &fenceCreateInfo, nullptr, reinterpret_cast<VkFence*>(&m_fence)) != VK_SUCCESS)
        LOG_CRITICAL("vkCreateSemaphore failed!");

    return make_shared<Swapchain>(glm::u32vec2{ m_viewConfigurationViews[0].recommendedImageRectWidth, m_viewConfigurationViews[0].recommendedImageRectHeight });
}

void XRServer::Poll()
{
    XrEventDataBuffer eventData{ };
    eventData.type = XR_TYPE_EVENT_DATA_BUFFER;
    auto XrPollEventsLambda = [&]() -> bool
    {
        eventData = {XR_TYPE_EVENT_DATA_BUFFER};
        return xrPollEvent(static_cast<XrInstance>(m_xrInstance), &eventData) == XR_SUCCESS;
    };

    while (XrPollEventsLambda())
    {
        switch (eventData.type)
        {
        case XR_TYPE_EVENT_DATA_EVENTS_LOST:
        {
            XrEventDataEventsLost* eventsLost = reinterpret_cast<XrEventDataEventsLost*>(&eventData);
            LOG_WARNING(string("OPENXR: Events Lost: ") + std::to_string(eventsLost->lostEventCount));
            break;
        }
        case XR_TYPE_EVENT_DATA_INSTANCE_LOSS_PENDING:
        {
            XrEventDataInstanceLossPending* instanceLossPending = reinterpret_cast<XrEventDataInstanceLossPending*>(&eventData);
            LOG_SUCCESS(string("OPENXR: Instance Loss Pending at: ") + std::to_string(instanceLossPending->lossTime));
            Engine::Quit();
            break;
        }
        case XR_TYPE_EVENT_DATA_INTERACTION_PROFILE_CHANGED:
        {
            XrEventDataInteractionProfileChanged* interactionProfileChanged = reinterpret_cast<XrEventDataInteractionProfileChanged*>(&eventData);
            LOG_WARNING("OPENXR: Interaction Profile changed");
            break;
        }
        case XR_TYPE_EVENT_DATA_REFERENCE_SPACE_CHANGE_PENDING:
        {
            XrEventDataReferenceSpaceChangePending* referenceSpaceChangePending = reinterpret_cast<XrEventDataReferenceSpaceChangePending*>(&eventData);
            LOG_WARNING("OPENXR: Reference Space Change pending");
            if (m_referenceSpace)
            {
                xrDestroySpace(static_cast<XrSpace>(m_referenceSpace));
                XrReferenceSpaceCreateInfo referenceSpaceCreate{ };
                referenceSpaceCreate.type = XR_TYPE_REFERENCE_SPACE_CREATE_INFO;
                referenceSpaceCreate.referenceSpaceType = XR_REFERENCE_SPACE_TYPE_LOCAL;
                referenceSpaceCreate.poseInReferenceSpace = { { 0.0f, 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f, 0.0f } };
                xrCreateReferenceSpace(static_cast<XrSession>(m_xrSession), &referenceSpaceCreate, reinterpret_cast<XrSpace*>(&m_referenceSpace));
            }
            break;
        }
        case XR_TYPE_EVENT_DATA_SESSION_STATE_CHANGED:
        {
            XrEventDataSessionStateChanged* sessionStateChanged = reinterpret_cast<XrEventDataSessionStateChanged*>(&eventData);
            if (sessionStateChanged->session != m_xrSession)
            {
                LOG_WARNING("XrEventDataSessionStateChanged for unknown Session");
                break;
            }

            if (sessionStateChanged->state == XR_SESSION_STATE_READY)
            {
                // SessionState is ready. Begin the XrSession using the XrViewConfigurationType.
                XrSessionBeginInfo sessionBeginInfo{XR_TYPE_SESSION_BEGIN_INFO};
                sessionBeginInfo.primaryViewConfigurationType = XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO;
                if (xrBeginSession(static_cast<XrSession>(m_xrSession), &sessionBeginInfo) != XR_SUCCESS)
                    LOG_CRITICAL("Failed to begin XR session.");
            }
            if (sessionStateChanged->state == XR_SESSION_STATE_STOPPING)
            {
                xrEndSession(static_cast<XrSession>(m_xrSession));
            }
            if (sessionStateChanged->state == XR_SESSION_STATE_EXITING)
            {
                Engine::Quit();
            }
            if (sessionStateChanged->state == XR_SESSION_STATE_LOSS_PENDING)
            {
                Engine::Quit();
            }
            m_sessionState = sessionStateChanged->state;
            break;
        }
        default: break;
        }
    }
}

bool XRServer::isEnding() const
{
    return m_sessionState == XR_SESSION_LOSS_PENDING
        || m_sessionState == XR_SESSION_STATE_STOPPING
        || m_sessionState == XR_SESSION_STATE_EXITING;
}

void XRServer::RenderFrame()
{
    XrFrameState frameState{ };
    frameState.type = XR_TYPE_FRAME_STATE;
    XrFrameWaitInfo frameWaitInfo{ };
    frameWaitInfo.type = XR_TYPE_FRAME_WAIT_INFO;
    xrWaitFrame(static_cast<XrSession>(m_xrSession), &frameWaitInfo, &frameState);

    XrFrameBeginInfo frameBeginInfo{ };
    frameBeginInfo.type = XR_TYPE_FRAME_BEGIN_INFO;
    xrBeginFrame(static_cast<XrSession>(m_xrSession), &frameBeginInfo);

    XrCompositionLayerProjection compositionLayer;
    if (frameState.shouldRender &&
        (m_sessionState == XR_SESSION_STATE_SYNCHRONIZED
            || m_sessionState == XR_SESSION_STATE_VISIBLE
            || m_sessionState == XR_SESSION_STATE_FOCUSED))
    {
        vector<XrView> views(m_viewConfigurationViews.size(), { XR_TYPE_VIEW });
        XrViewState viewState{ };
        viewState.type = XR_TYPE_VIEW_STATE;
        XrViewLocateInfo viewLocateInfo{ };
        viewLocateInfo.type = XR_TYPE_VIEW_LOCATE_INFO;
        viewLocateInfo.viewConfigurationType = XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO;
        viewLocateInfo.displayTime = frameState.predictedDisplayTime;
        viewLocateInfo.space = static_cast<XrSpace>(m_referenceSpace);
        uint32_t viewCount = 0;
        xrLocateViews(static_cast<XrSession>(m_xrSession), &viewLocateInfo, &viewState, static_cast<uint32_t>(views.size()), &viewCount, views.data());

        vector<XrCompositionLayerProjectionView> projectionViews;
        projectionViews.resize(viewCount, { XR_TYPE_COMPOSITION_LAYER_PROJECTION_VIEW });

        for (uint32_t i = 0; i < viewCount; ++i)
        {
            auto imageIndices = RenderServer::GetSwapchain()->AcquireImageIndices(i);

            const uint32_t width = m_viewConfigurationViews[i].recommendedImageRectWidth;
            const uint32_t height = m_viewConfigurationViews[i].recommendedImageRectHeight;

            projectionViews[i] = { XR_TYPE_COMPOSITION_LAYER_PROJECTION_VIEW };
            projectionViews[i].pose = views[i].pose;
            projectionViews[i].fov = views[i].fov;
            projectionViews[i].subImage.swapchain = static_cast<XrSwapchain>(RenderServer::GetSwapchain()->GetSwapchain(i));
            projectionViews[i].subImage.imageRect.offset.x = 0;
            projectionViews[i].subImage.imageRect.offset.y = 0;
            projectionViews[i].subImage.imageRect.extent.width = static_cast<int32_t>(width);
            projectionViews[i].subImage.imageRect.extent.height = static_cast<int32_t>(height);
            projectionViews[i].subImage.imageArrayIndex = 0;

            // finally actually do some rendering
            vkWaitForFences(static_cast<VkDevice>(RenderServer::GetDevice()), 1, reinterpret_cast<VkFence*>(&m_fence), true, UINT64_MAX);
            vkResetFences(static_cast<VkDevice>(RenderServer::GetDevice()), 1, reinterpret_cast<VkFence*>(&m_fence));

            // TODO: destroy existing framebuffer and command buffer
            // TODO: prepare command buffer
            // TODO: begin command buffer
            //m_graphicsAPI->BeginRendering();
            // TODO: clear each image
            //m_graphicsAPI->ClearColor(colorSwapchainInfo.imageViews[colorImageIndex], 0.17f, 0.17f, 0.17f, 1.00f);
            //m_graphicsAPI->ClearDepth(depthSwapchainInfo.imageViews[depthImageIndex], 1.0f);
            // TODO: create framebuffer (with the two images)
            // TODO: begin render pass with no clear values
            //m_graphicsAPI->SetRenderAttachments(&colorSwapchainInfo.imageViews[colorImageIndex], 1, depthSwapchainInfo.imageViews[depthImageIndex], width, height, m_pipeline);

            // TODO: update camera matrices but slightly differently (pose, fov)
            // XrMatrix4x4f proj;
            // XrMatrix4x4f_CreateProjectionFov(&proj, m_apiType, views[i].fov, nearZ, farZ);
            // XrMatrix4x4f toView;
            // XrVector3f scale1m{1.0f, 1.0f, 1.0f};
            // XrMatrix4x4f_CreateTranslationRotationScale(&toView, &views[i].pose.position, &views[i].pose.orientation, &scale1m);
            // XrMatrix4x4f view;
            // XrMatrix4x4f_InvertRigidBody(&view, &toView);
            // XrMatrix4x4f_Multiply(&cameraConstants.viewProj, &proj, &view);

            // TODO: something something something
            // rendering a box
            // XrMatrix4x4f_CreateTranslationRotationScale(&cameraConstants.model, &pose.position, &pose.orientation, &scale);
            // XrMatrix4x4f_Multiply(&cameraConstants.modelViewProj, &cameraConstants.viewProj, &cameraConstants.model);
            // cameraConstants.color = {color.x, color.y, color.z, 1.0};
            // size_t offsetCameraUB = sizeof(CameraConstants) * renderCuboidIndex;

            // m_graphicsAPI->SetPipeline(m_pipeline);

            // m_graphicsAPI->SetBufferData(m_uniformBuffer_Camera, offsetCameraUB, sizeof(CameraConstants), &cameraConstants);
            // m_graphicsAPI->SetDescriptor({0, m_uniformBuffer_Camera, GraphicsAPI::DescriptorInfo::Type::BUFFER, GraphicsAPI::DescriptorInfo::Stage::VERTEX, false, offsetCameraUB, sizeof(CameraConstants)});
            // m_graphicsAPI->SetDescriptor({1, m_uniformBuffer_Normals, GraphicsAPI::DescriptorInfo::Type::BUFFER, GraphicsAPI::DescriptorInfo::Stage::VERTEX, false, 0, sizeof(normals)});

            // m_graphicsAPI->UpdateDescriptors();

            // m_graphicsAPI->SetVertexBuffers(&m_vertexBuffer, 1);
            // m_graphicsAPI->SetIndexBuffer(m_indexBuffer);
            // m_graphicsAPI->DrawIndexed(36);

            // TODO: end the render pass
            // TODO: draw the post-process pass....
            // TODO: end the command buffer
            // TODO: submit to queue
            //m_graphicsAPI->EndRendering();

            XrSwapchainImageReleaseInfo releaseInfo{ };
            releaseInfo.type = XR_TYPE_SWAPCHAIN_IMAGE_RELEASE_INFO;
            xrReleaseSwapchainImage(colorSwapchainInfo.swapchain, &releaseInfo);
            xrReleaseSwapchainImage(depthSwapchainInfo.swapchain, &releaseInfo);
        }

        // Fill out the XrCompositionLayerProjection structure for usage with xrEndFrame().
        compositionLayer.layerFlags = XR_COMPOSITION_LAYER_BLEND_TEXTURE_SOURCE_ALPHA_BIT | XR_COMPOSITION_LAYER_CORRECT_CHROMATIC_ABERRATION_BIT;
        compositionLayer.space = static_cast<XrSpace>(m_referenceSpace);
        compositionLayer.viewCount = static_cast<uint32_t>(projectionViews.size());
        compositionLayer.views = projectionViews.data();
    }

    XrFrameEndInfo frameEndInfo{ };
    frameEndInfo.type = XR_TYPE_FRAME_END_INFO;
    frameEndInfo.displayTime = frameState.predictedDisplayTime;
    frameEndInfo.environmentBlendMode = XR_ENVIRONMENT_BLEND_MODE_OPAQUE;
    frameEndInfo.layerCount = 1;
    XrCompositionLayerBaseHeader* compositionLayers[1] = { reinterpret_cast<XrCompositionLayerBaseHeader*>(&compositionLayer) };
    frameEndInfo.layers = compositionLayers;
    if (xrEndFrame(static_cast<XrSession>(m_xrSession), &frameEndInfo) != XR_SUCCESS)
        LOG_ERROR("xrEndFrame failed!");
}

XRServer::XRServer()
{
    m_sessionState = XR_SESSION_STATE_UNKNOWN;
}

XRServer::~XRServer()
{
    vkDestroyFence(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkFence>(m_fence), nullptr);
    xrDestroySpace(static_cast<XrSpace>(m_referenceSpace));
    xrDestroySession(static_cast<XrSession>(m_xrSession));
#if defined(VK_DEBUG)
    PFN_xrDestroyDebugUtilsMessengerEXT xrDestroyDebugUtilsMessengerEXT;
    xrGetInstanceProcAddr(static_cast<XrInstance>(m_xrInstance), "xrDestroyDebugUtilsMessengerEXT", (PFN_xrVoidFunction *)&xrDestroyDebugUtilsMessengerEXT);
    xrDestroyDebugUtilsMessengerEXT(static_cast<XrDebugUtilsMessengerEXT>(m_debugUtilsMessenger));
#endif
    xrDestroyInstance(static_cast<XrInstance>(m_xrInstance));
}

GPUHandle XRServer::GetSession()
{
    return m_xrSession;
}

#endif
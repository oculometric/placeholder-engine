#if defined(XR_RENDERING)

#include <xr_graphics.h>
#include <graphics.h>
#include <logger.h>
#include <graphics.h>
#include <engine.h>
#include <thread>
#include "xr_helper.h"
#include <input.h>
#include <xr_linear.h>

using namespace PEngine;
using namespace std;

static XRServer* s_instance = nullptr;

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

    InitActions();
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
        if (IsEnding())
            return false;
    }

    XrReferenceSpaceCreateInfo referenceSpaceCreate{ };
    referenceSpaceCreate.type = XR_TYPE_REFERENCE_SPACE_CREATE_INFO;
    referenceSpaceCreate.referenceSpaceType = XR_REFERENCE_SPACE_TYPE_LOCAL;
    referenceSpaceCreate.poseInReferenceSpace = { { 0.0f, 0.0f, 0.0f, 1.0f }, { 0.0f, 1.7f, 0.0f } };
    xrCreateReferenceSpace(static_cast<XrSession>(m_xrSession), &referenceSpaceCreate, reinterpret_cast<XrSpace*>(&m_referenceSpace));

    VkCommandBufferAllocateInfo allocInfo{ };
    allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocInfo.commandBufferCount = 1;
    allocInfo.commandPool = static_cast<VkCommandPool>(RenderServer::GetCommandPool());
    allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    vkAllocateCommandBuffers(static_cast<VkDevice>(RenderServer::GetDevice()), &allocInfo, reinterpret_cast<VkCommandBuffer*>(&m_commandBuffer));

    vector<VkAttachmentDescription> attachments;
	VkAttachmentDescription colourAttachment{ };
	colourAttachment.format = static_cast<VkFormat>(Swapchain::GetSwapchainImageFormat());
	colourAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
	colourAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
	colourAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
	colourAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
	colourAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
	colourAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
	colourAttachment.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
	attachments.push_back(colourAttachment);

	VkAttachmentDescription depthAttachment{ };
	depthAttachment.format = static_cast<VkFormat>(Swapchain::GetDepthImageFormat());
	depthAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
	depthAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
	depthAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
	depthAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
	depthAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_STORE;
	depthAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
	depthAttachment.finalLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
	attachments.push_back(depthAttachment);

	VkAttachmentReference colourAttachmentRef{ };
	colourAttachmentRef.attachment = 0;
	colourAttachmentRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

	VkAttachmentReference depthAttachmentRef{ };
	depthAttachmentRef.attachment = 1;
	depthAttachmentRef.layout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

	VkSubpassDescription subpass{ };
	subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
	subpass.colorAttachmentCount = 1;
	subpass.pColorAttachments = &colourAttachmentRef;
	subpass.pDepthStencilAttachment = &depthAttachmentRef;

	vector<VkSubpassDependency> dependencies;
	VkSubpassDependency dependency{ };
	dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
	dependency.dstSubpass = 0;
	dependency.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
	dependency.srcStageMask |= VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
	dependency.srcAccessMask = 0;
	dependency.srcAccessMask |= VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
	dependency.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
	dependency.dstStageMask |= VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
	dependency.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
	dependency.dstAccessMask |= VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
	
	dependencies.push_back(dependency);

	VkRenderPassCreateInfo renderPassCreateInfo{ };
	renderPassCreateInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
	renderPassCreateInfo.attachmentCount = static_cast<uint32_t>(attachments.size());
	renderPassCreateInfo.pAttachments = attachments.data();
	renderPassCreateInfo.subpassCount = 1;
	renderPassCreateInfo.pSubpasses = &subpass;
	renderPassCreateInfo.dependencyCount = static_cast<uint32_t>(dependencies.size());
	renderPassCreateInfo.pDependencies = dependencies.data();

	if (vkCreateRenderPass(static_cast<VkDevice>(RenderServer::GetDevice()), &renderPassCreateInfo, nullptr, reinterpret_cast<VkRenderPass*>(&m_renderPass)) != VK_SUCCESS)
		LOG_CRITICAL("vkCreateRenderPass failed!");

    return true;
}

void XRServer::InitActions()
{
    XrActionSetCreateInfo actionSetCreateInfo{ };
    actionSetCreateInfo.type = XR_TYPE_ACTION_SET_CREATE_INFO;
    strncpy(actionSetCreateInfo.actionSetName, "pengine-actionset", XR_MAX_ACTION_SET_NAME_SIZE);
    strncpy(actionSetCreateInfo.localizedActionSetName, "Placeholder Engine Action Set", XR_MAX_LOCALIZED_ACTION_SET_NAME_SIZE);
    actionSetCreateInfo.priority = 0;

    if (xrCreateActionSet(static_cast<XrInstance>(m_xrInstance), &actionSetCreateInfo, reinterpret_cast<XrActionSet*>(&m_actionSet)) != XR_SUCCESS)
		LOG_CRITICAL("xrCreateActionSet failed!");

    auto GetPath = [this](const char* path) -> XrPath
    {
        XrPath path2;
        xrStringToPath(static_cast<XrInstance>(m_xrInstance), path, &path2);
        return path2;
    };

    m_handPaths[0] = reinterpret_cast<GPUHandle>(GetPath("/user/hand/left"));
    m_handPaths[1] = reinterpret_cast<GPUHandle>(GetPath("/user/hand/right"));

    auto AddAction = [this](XrAction& action, const char* name, XrActionType type) -> void
    {
        XrActionCreateInfo actionCreateInfo{ };
        actionCreateInfo.type = XR_TYPE_ACTION_CREATE_INFO;
        actionCreateInfo.actionType = type;
        actionCreateInfo.countSubactionPaths = (uint32_t)m_handPaths.size();
        actionCreateInfo.subactionPaths = reinterpret_cast<XrPath*>(m_handPaths.data());
        strncpy(actionCreateInfo.actionName, name, XR_MAX_ACTION_NAME_SIZE);
        strncpy(actionCreateInfo.localizedActionName, name, XR_MAX_LOCALIZED_ACTION_NAME_SIZE);
        if (xrCreateAction(static_cast<XrActionSet>(m_actionSet), &actionCreateInfo, &action) != XR_SUCCESS)
            LOG_CRITICAL("xrCreateAction failed!");
    };
    AddAction(reinterpret_cast<XrAction&>(m_floatActions[0]), "trigger", XR_ACTION_TYPE_FLOAT_INPUT);
    AddAction(reinterpret_cast<XrAction&>(m_floatActions[1]), "grip", XR_ACTION_TYPE_FLOAT_INPUT);
    AddAction(reinterpret_cast<XrAction&>(m_buttonActions[0]), "a", XR_ACTION_TYPE_BOOLEAN_INPUT);
    AddAction(reinterpret_cast<XrAction&>(m_buttonActions[1]), "b", XR_ACTION_TYPE_BOOLEAN_INPUT);
    AddAction(reinterpret_cast<XrAction&>(m_handPoseAction), "pose", XR_ACTION_TYPE_POSE_INPUT);

    auto SuggestBindings = [this, GetPath](const char* profilePath, std::vector<XrActionSuggestedBinding> bindings) -> bool
    {
        XrInteractionProfileSuggestedBinding interactionProfileSuggestedBinding{ }; 
        interactionProfileSuggestedBinding.type = XR_TYPE_INTERACTION_PROFILE_SUGGESTED_BINDING;
        interactionProfileSuggestedBinding.interactionProfile = GetPath(profilePath);
        interactionProfileSuggestedBinding.suggestedBindings = bindings.data();
        interactionProfileSuggestedBinding.countSuggestedBindings = (uint32_t)bindings.size();
        if (xrSuggestInteractionProfileBindings(static_cast<XrInstance>(m_xrInstance), &interactionProfileSuggestedBinding) == XR_SUCCESS)
            return true;
        return false;
    };

    bool foundBinding = false;
    foundBinding |= SuggestBindings("/interaction_profiles/khr/simple_controller",
        {
            { static_cast<XrAction>(m_buttonActions[0]), GetPath("/user/hand/left/input/select/click") },
            { static_cast<XrAction>(m_buttonActions[0]), GetPath("/user/hand/right/input/select/click") },
            { static_cast<XrAction>(m_buttonActions[1]), GetPath("/user/hand/left/input/menu/click") },
            { static_cast<XrAction>(m_buttonActions[1]), GetPath("/user/hand/right/input/menu/click") },
            { static_cast<XrAction>(m_handPoseAction),   GetPath("/user/hand/left/input/grip/pose") },
            { static_cast<XrAction>(m_handPoseAction),   GetPath("/user/hand/right/input/grip/pose") },
        });
    foundBinding |= SuggestBindings("/interaction_profiles/oculus/touch_controller",
        {
            { static_cast<XrAction>(m_buttonActions[0]), GetPath("/user/hand/left/input/a/click") },
            { static_cast<XrAction>(m_buttonActions[0]), GetPath("/user/hand/right/input/a/click") },
            { static_cast<XrAction>(m_buttonActions[1]), GetPath("/user/hand/left/input/b/click") },
            { static_cast<XrAction>(m_buttonActions[1]), GetPath("/user/hand/right/input/b/click") },
            { static_cast<XrAction>(m_floatActions[0]),  GetPath("/user/hand/left/input/trigger/value") },
            { static_cast<XrAction>(m_floatActions[0]),  GetPath("/user/hand/right/input/trigger/value") },
            { static_cast<XrAction>(m_floatActions[1]),  GetPath("/user/hand/left/input/squeeze/value") },
            { static_cast<XrAction>(m_floatActions[1]),  GetPath("/user/hand/right/input/squeeze/value") },
            { static_cast<XrAction>(m_handPoseAction),   GetPath("/user/hand/left/input/grip/pose") },
            { static_cast<XrAction>(m_handPoseAction),   GetPath("/user/hand/right/input/grip/pose") },
        });
    if (!foundBinding)
    {
        LOG_CRITICAL("unable to bind XR actions");
    }

    auto CreateActionPoseSpace = [this, GetPath](XrAction xrAction, const char* subactionPath = nullptr) -> XrSpace
    {
        XrSpace xrSpace;
        const XrPosef xrPoseIdentity = {{0.0f, 0.0f, 0.0f, 1.0f}, {0.0f, 0.0f, 0.0f}};
        XrActionSpaceCreateInfo actionSpaceCI{ XR_TYPE_ACTION_SPACE_CREATE_INFO };
        actionSpaceCI.action = xrAction;
        actionSpaceCI.poseInActionSpace = xrPoseIdentity;
        if (subactionPath)
            actionSpaceCI.subactionPath = GetPath(subactionPath);
        xrCreateActionSpace(static_cast<XrSession>(m_xrSession), &actionSpaceCI, &xrSpace);
        return xrSpace;
    };
    m_handPoseSpace[0] = CreateActionPoseSpace(static_cast<XrAction>(m_handPoseAction), "/user/hand/left");
    m_handPoseSpace[1] = CreateActionPoseSpace(static_cast<XrAction>(m_handPoseAction), "/user/hand/right");

    XrSessionActionSetsAttachInfo actionSetAttachInfo{XR_TYPE_SESSION_ACTION_SETS_ATTACH_INFO};
    actionSetAttachInfo.countActionSets = 1;
    actionSetAttachInfo.actionSets = reinterpret_cast<XrActionSet*>(&m_actionSet);
    xrAttachSessionActionSets(static_cast<XrSession>(m_xrSession), &actionSetAttachInfo);
}

std::shared_ptr<Swapchain> XRServer::CreateSwapchain()
{
    VkFenceCreateInfo fenceCreateInfo{ };
    fenceCreateInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    fenceCreateInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;
    if (vkCreateFence(static_cast<VkDevice>(RenderServer::GetDevice()), &fenceCreateInfo, nullptr, reinterpret_cast<VkFence*>(&m_fence)) != VK_SUCCESS)
        LOG_CRITICAL("vkCreateSemaphore failed!");

    auto swapchain = make_shared<Swapchain>(glm::u32vec2{ m_viewConfigurationViews[0].recommendedImageRectWidth, m_viewConfigurationViews[0].recommendedImageRectHeight });
    
    return swapchain;
}

void XRServer::FinishSetup()
{
    for (size_t i = 0; i < m_viewConfigurationViews.size(); ++i)
    {
        auto material = make_shared<Material>(
            make_shared<Shader>("res://shaders/postprocess", sizeof(glm::vec3), 1),
            false, false, false, false);
        m_postProcessMats.push_back(material);
    }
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
            RecordBindings();
            LOG_SUCCESS("OPENXR: Interaction Profile changed");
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
                referenceSpaceCreate.poseInReferenceSpace = { { 0.0f, 0.0f, 0.0f, 1.0f }, { 0.0f, 1.7f, 0.0f } };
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

void XRServer::PollInputs(XrTime predictedTime)
{
    XrActiveActionSet activeActionSet{ };
    activeActionSet.actionSet = static_cast<XrActionSet>(m_actionSet);
    activeActionSet.subactionPath = XR_NULL_PATH;
    XrActionsSyncInfo actionsSyncInfo{ XR_TYPE_ACTIONS_SYNC_INFO };
    actionsSyncInfo.countActiveActionSets = 1;
    actionsSyncInfo.activeActionSets = &activeActionSet;
    xrSyncActions(reinterpret_cast<XrSession>(m_xrSession), &actionsSyncInfo);
    XrActionStateGetInfo actionStateGetInfo{XR_TYPE_ACTION_STATE_GET_INFO};
    actionStateGetInfo.action = static_cast<XrAction>(m_handPoseAction);
    for (int i = 0; i < 2; i++)
    {
        actionStateGetInfo.subactionPath = reinterpret_cast<XrPath>(m_handPaths[i]);
        XrActionStatePose handPose;
        xrGetActionStatePose(reinterpret_cast<XrSession>(m_xrSession), &actionStateGetInfo, &handPose);
        if (handPose.isActive)
        {
            XrSpaceLocation spaceLocation{XR_TYPE_SPACE_LOCATION};
            XrResult res = xrLocateSpace(static_cast<XrSpace>(m_handPoseSpace[i]), reinterpret_cast<XrSpace>(m_referenceSpace), predictedTime, &spaceLocation);
            if (XR_UNQUALIFIED_SUCCESS(res) &&
                (spaceLocation.locationFlags & XR_SPACE_LOCATION_POSITION_VALID_BIT) != 0 &&
                (spaceLocation.locationFlags & XR_SPACE_LOCATION_ORIENTATION_VALID_BIT) != 0)
            {
                XrMatrix4x4f toWorld;
                XrVector3f scale1m{ 1.0f, 1.0f, 1.0f };
                XrMatrix4x4f_CreateTranslationRotationScale(&toWorld, &spaceLocation.pose.position, &spaceLocation.pose.orientation, &scale1m);
                glm::mat4 mat;
                memcpy(static_cast<void*>(&mat), static_cast<void*>(&toWorld), sizeof(glm::mat4));
                m_handPose[i] = mat;
                Input::SetHandPose(mat, i);
            } else
            {
                //m_handPoseState[i].isActive = false;
            }
        }

        Input::GamepadState state;
        XrActionStateFloat floatState;
        actionStateGetInfo.action = static_cast<XrAction>(m_floatActions[0]);
        xrGetActionStateFloat(reinterpret_cast<XrSession>(m_xrSession), &actionStateGetInfo, &floatState);
        if (floatState.isActive)
            state.buttons[i ? Input::GamepadButton::GAMEPAD_RTRIGGER : Input::GamepadButton::GAMEPAD_LTRIGGER] = floatState.currentState;
        actionStateGetInfo.action = static_cast<XrAction>(m_floatActions[1]);
        xrGetActionStateFloat(reinterpret_cast<XrSession>(m_xrSession), &actionStateGetInfo, &floatState);
        if (floatState.isActive)
            state.buttons[i ? Input::GamepadButton::GAMEPAD_RBUTTON : Input::GamepadButton::GAMEPAD_LBUTTON] = floatState.currentState;
        XrActionStateBoolean boolState;
        actionStateGetInfo.action = static_cast<XrAction>(m_buttonActions[0]);
        xrGetActionStateBoolean(reinterpret_cast<XrSession>(m_xrSession), &actionStateGetInfo, &boolState);
        if (boolState.isActive)
            state.buttons[i ? Input::GamepadButton::GAMEPAD_A : Input::GamepadButton::GAMEPAD_X] = boolState.currentState;
        actionStateGetInfo.action = static_cast<XrAction>(m_buttonActions[1]);
        xrGetActionStateBoolean(reinterpret_cast<XrSession>(m_xrSession), &actionStateGetInfo, &boolState);
        if (boolState.isActive)
            state.buttons[i ? Input::GamepadButton::GAMEPAD_B : Input::GamepadButton::GAMEPAD_Y] = boolState.currentState;
        Input::SetGamepadState(state);
    }
}

bool XRServer::IsEnding() const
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

    PollInputs(frameState.predictedDisplayTime);

    XrFrameBeginInfo frameBeginInfo{ };
    frameBeginInfo.type = XR_TYPE_FRAME_BEGIN_INFO;
    XrResult result = xrBeginFrame(static_cast<XrSession>(m_xrSession), &frameBeginInfo);
    if (result != XR_SUCCESS)
    {
        if (result != XR_FRAME_DISCARDED)
            LOG_ERROR("xrBeginFrame failed: " + std::to_string(result));
        return;
    }

    XrCompositionLayerProjection compositionLayer{ };
    compositionLayer.type = XR_TYPE_COMPOSITION_LAYER_PROJECTION;
    compositionLayer.space = static_cast<XrSpace>(m_referenceSpace);
    vector<XrCompositionLayerProjectionView> projectionViews;
    bool didRender = frameState.shouldRender &&
        (m_sessionState == XR_SESSION_STATE_READY || m_sessionState == XR_SESSION_STATE_SYNCHRONIZED
            || m_sessionState == XR_SESSION_STATE_VISIBLE
            || m_sessionState == XR_SESSION_STATE_FOCUSED);
    if (didRender)
    {
        m_views.clear();
        m_views.resize(m_viewConfigurationViews.size(), { XR_TYPE_VIEW });
        XrViewState viewState{ };
        viewState.type = XR_TYPE_VIEW_STATE;
        XrViewLocateInfo viewLocateInfo{ };
        viewLocateInfo.type = XR_TYPE_VIEW_LOCATE_INFO;
        viewLocateInfo.viewConfigurationType = XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO;
        viewLocateInfo.displayTime = frameState.predictedDisplayTime;
        viewLocateInfo.space = static_cast<XrSpace>(m_referenceSpace);
        uint32_t viewCount = 0;
        result = xrLocateViews(static_cast<XrSession>(m_xrSession), &viewLocateInfo, &viewState, static_cast<uint32_t>(m_views.size()), &viewCount, m_views.data());
        if (result) LOG_ERROR("xrLocateViews: " + std::to_string(result));

        projectionViews.resize(viewCount, { XR_TYPE_COMPOSITION_LAYER_PROJECTION_VIEW });

        for (uint32_t i = 0; i < viewCount; ++i)
        {
            auto imageIndices = RenderServer::GetSwapchain()->AcquireImageIndices(i);
            auto images = pair<VkImage, VkImage>{
                static_cast<VkImage>(RenderServer::GetSwapchain()->GetImage(imageIndices.first, false, i)),
                static_cast<VkImage>(RenderServer::GetSwapchain()->GetImage(imageIndices.second, true, i))
            };
            auto swapchains = pair<XrSwapchain, XrSwapchain>{
                static_cast<XrSwapchain>(RenderServer::GetSwapchain()->GetSwapchain(i * 2)),
                static_cast<XrSwapchain>(RenderServer::GetSwapchain()->GetSwapchain((i * 2) + 1))
            };

            const uint32_t width = m_viewConfigurationViews[i].recommendedImageRectWidth;
            const uint32_t height = m_viewConfigurationViews[i].recommendedImageRectHeight;

            projectionViews[i] = { XR_TYPE_COMPOSITION_LAYER_PROJECTION_VIEW };
            projectionViews[i].pose = m_views[i].pose;
            projectionViews[i].fov = m_views[i].fov;
            projectionViews[i].subImage.swapchain = swapchains.first;
            projectionViews[i].subImage.imageRect.offset.x = 0;
            projectionViews[i].subImage.imageRect.offset.y = 0;
            projectionViews[i].subImage.imageRect.extent.width = static_cast<int32_t>(width);
            projectionViews[i].subImage.imageRect.extent.height = static_cast<int32_t>(height);
            projectionViews[i].subImage.imageArrayIndex = 0;

            // finally actually do some rendering
            VkResult result2 = vkWaitForFences(static_cast<VkDevice>(RenderServer::GetDevice()), 1, reinterpret_cast<VkFence*>(&m_fence), true, UINT64_MAX);
            if (result2) LOG_ERROR("vkWaitForFences: " + std::to_string(result2));
            result2 = vkResetFences(static_cast<VkDevice>(RenderServer::GetDevice()), 1, reinterpret_cast<VkFence*>(&m_fence));
            if (result2) LOG_ERROR("vkResetFences: " + std::to_string(result2));

            if (m_framebuffer)
                vkDestroyFramebuffer(static_cast<VkDevice>(RenderServer::GetDevice()), static_cast<VkFramebuffer>(m_framebuffer), nullptr);
            result2 = vkResetCommandBuffer(static_cast<VkCommandBuffer>(m_commandBuffer), 0);
            if (result2) LOG_ERROR("vkResetCommandBuffer: " + std::to_string(result2));

            VkCommandBufferBeginInfo beginInfo;
            beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
            beginInfo.pNext = nullptr;
            beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
            beginInfo.pInheritanceInfo = nullptr;
            result2 = vkBeginCommandBuffer(static_cast<VkCommandBuffer>(m_commandBuffer), &beginInfo);
            if (result2) LOG_ERROR("vkBeginCommandBuffer: " + std::to_string(result2));
            VkImageSubresourceRange range;
            range.baseArrayLayer = 0;
            range.layerCount = 1;
            range.baseMipLevel = 0;
            range.levelCount = 1;
            range.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
            VkClearColorValue clearColorValue;
            clearColorValue.float32[0] = 1.0f;
            clearColorValue.float32[1] = 0.0f;
            clearColorValue.float32[2] = 0.0f;
            clearColorValue.float32[3] = 1.0f;
            vkCmdClearColorImage(static_cast<VkCommandBuffer>(m_commandBuffer), 
                                static_cast<VkImage>(images.first), 
                                static_cast<VkImageLayout>(VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL), 
                                &clearColorValue,
                                1, &range);
            range.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
            VkClearDepthStencilValue clearDepthValue;
            clearDepthValue.depth = 1.0f;
            vkCmdClearDepthStencilImage(static_cast<VkCommandBuffer>(m_commandBuffer), 
                                        static_cast<VkImage>(images.second), 
                                        static_cast<VkImageLayout>(VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL), 
                                        &clearDepthValue,
                                        1, &range);
            VkFramebufferCreateInfo framebufferCreate;
            framebufferCreate.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
            framebufferCreate.pNext = nullptr;
            framebufferCreate.flags = 0;
            framebufferCreate.renderPass = static_cast<VkRenderPass>(m_renderPass);
            array<VkImageView, 2> attachments =
            {
                static_cast<VkImageView>(RenderServer::GetSwapchain()->GetImageView(imageIndices.first, false, i)),
                static_cast<VkImageView>(RenderServer::GetSwapchain()->GetImageView(imageIndices.second, true, i))
            };
            framebufferCreate.attachmentCount = static_cast<uint32_t>(attachments.size());
            framebufferCreate.pAttachments = attachments.data();
            framebufferCreate.width = width;
            framebufferCreate.height = height;
            framebufferCreate.layers = 1;
            result2 = vkCreateFramebuffer(static_cast<VkDevice>(RenderServer::GetDevice()), &framebufferCreate, nullptr, reinterpret_cast<VkFramebuffer*>(&m_framebuffer));
            if (result2) LOG_ERROR("vkCreateFramebuffer: " + std::to_string(result2));

            RenderServer::GetServer()->RecordRenderCommands(m_commandBuffer, i);

            VkRenderPassBeginInfo renderPassBegin;
            renderPassBegin.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
            renderPassBegin.pNext = nullptr;
            renderPassBegin.renderPass = static_cast<VkRenderPass>(m_renderPass);
            renderPassBegin.framebuffer = static_cast<VkFramebuffer>(m_framebuffer);
            renderPassBegin.renderArea.offset = { 0, 0 };
            renderPassBegin.renderArea.extent.width = framebufferCreate.width;
            renderPassBegin.renderArea.extent.height = framebufferCreate.height;
            renderPassBegin.clearValueCount = 0;
            renderPassBegin.pClearValues = nullptr;
            vkCmdBeginRenderPass(static_cast<VkCommandBuffer>(m_commandBuffer), &renderPassBegin, VK_SUBPASS_CONTENTS_INLINE);

            m_postProcessMats[i]->GetUniforms()->SetTexture(1, RenderServer::GetRenderPassOutput());
            m_postProcessMats[i]->Bind(m_commandBuffer, 0);
            RenderServer::GetQuadMesh()->Draw(m_commandBuffer, 0);
        
            vkCmdEndRenderPass(static_cast<VkCommandBuffer>(m_commandBuffer));
            result2 = vkEndCommandBuffer(static_cast<VkCommandBuffer>(m_commandBuffer));
            if (result2) LOG_ERROR("vkEndCommandBuffer: " + std::to_string(result2));
            VkSubmitInfo submitInfo{ };
            submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
            submitInfo.pNext = nullptr;
            submitInfo.waitSemaphoreCount = 0;
            submitInfo.pWaitSemaphores = VK_NULL_HANDLE;
            submitInfo.pWaitDstStageMask = VK_NULL_HANDLE;
            submitInfo.commandBufferCount = 1;
            submitInfo.pCommandBuffers = reinterpret_cast<VkCommandBuffer*>(&m_commandBuffer);
            submitInfo.signalSemaphoreCount = 0;
            submitInfo.pSignalSemaphores = VK_NULL_HANDLE;

            result2 = vkQueueSubmit(static_cast<VkQueue>(RenderServer::GetGraphicsQueue()), 1, &submitInfo, static_cast<VkFence>(m_fence));
            if (result2) LOG_ERROR("vkQueueSubmit: " + std::to_string(result2));

            XrSwapchainImageReleaseInfo releaseInfo{ };
            releaseInfo.type = XR_TYPE_SWAPCHAIN_IMAGE_RELEASE_INFO;
            result = xrReleaseSwapchainImage(swapchains.first, &releaseInfo);
            if (result) LOG_ERROR("xrReleaseSwapchainImage: " + std::to_string(result));
            result = xrReleaseSwapchainImage(swapchains.second, &releaseInfo);
            if (result) LOG_ERROR("xrReleaseSwapchainImage: " + std::to_string(result));
        }

        compositionLayer.layerFlags = XR_COMPOSITION_LAYER_BLEND_TEXTURE_SOURCE_ALPHA_BIT | XR_COMPOSITION_LAYER_CORRECT_CHROMATIC_ABERRATION_BIT;
        compositionLayer.space = static_cast<XrSpace>(m_referenceSpace);
        compositionLayer.viewCount = static_cast<uint32_t>(projectionViews.size());
        compositionLayer.views = projectionViews.data();
    }

    XrFrameEndInfo frameEndInfo{ };
    frameEndInfo.type = XR_TYPE_FRAME_END_INFO;
    frameEndInfo.displayTime = frameState.predictedDisplayTime;
    frameEndInfo.environmentBlendMode = XR_ENVIRONMENT_BLEND_MODE_OPAQUE;
    XrCompositionLayerBaseHeader* compositionLayers[1];
    if (didRender)
    {
        frameEndInfo.layerCount = 1;
        compositionLayers[0] = reinterpret_cast<XrCompositionLayerBaseHeader*>(&compositionLayer);
        frameEndInfo.layers = compositionLayers;
    }
    else
    {
        frameEndInfo.layerCount = 0;
    }
    result = xrEndFrame(static_cast<XrSession>(m_xrSession), &frameEndInfo);
    if (result != XR_SUCCESS)
        LOG_ERROR("xrEndFrame failed: " + std::to_string(result));
}

void XRServer::RecordBindings()
{
    if (m_xrSession)
    {
        XrInteractionProfileState interactionProfile = {XR_TYPE_INTERACTION_PROFILE_STATE, 0, 0};
        auto result = xrGetCurrentInteractionProfile(static_cast<XrSession>(m_xrSession), reinterpret_cast<XrPath>(m_handPaths[0]), &interactionProfile);
        if (result != XR_SUCCESS)
            LOG_ERROR("cant get interaction profile " + std::to_string(result));
        char buf[128];
        uint32_t size = 0;
        result = xrPathToString(static_cast<XrInstance>(m_xrInstance), interactionProfile.interactionProfile, 128, &size, buf);
        if (result != XR_SUCCESS)
            LOG_ERROR("cant get path profile " + std::to_string(result));
        std::string s;
        s.resize(size);
        memcpy(s.data(), buf, size);
        LOG_WARNING(s);
        xrGetCurrentInteractionProfile(static_cast<XrSession>(m_xrSession), reinterpret_cast<XrPath>(m_handPaths[1]), &interactionProfile);
    }
}

XRServer::XRServer()
{
    m_sessionState = XR_SESSION_STATE_UNKNOWN;
    s_instance = this;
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

glm::mat4 XRServer::CreateProjectionMatrix(uint32_t eye, float near, float far)
{
    XrMatrix4x4f proj;
    XrMatrix4x4f_CreateProjectionFov(&proj, GRAPHICS_VULKAN, s_instance->m_views[eye].fov, near, far);
    glm::mat4 mat;
    memcpy(static_cast<void*>(&mat), static_cast<void*>(&proj), sizeof(glm::mat4));
    return mat;
}

glm::mat4 XRServer::CreateViewMatrix(uint32_t eye)
{
    XrMatrix4x4f toView;
    XrVector3f scale1m{ 1.0f, 1.0f, 1.0f };
    XrMatrix4x4f_CreateTranslationRotationScale(&toView, &s_instance->m_views[eye].pose.position, &s_instance->m_views[eye].pose.orientation, &scale1m);
    glm::mat4 mat;
    memcpy(static_cast<void*>(&mat), static_cast<void*>(&toView), sizeof(glm::mat4));
    return mat;
}

#endif
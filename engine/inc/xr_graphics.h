#pragma once

#if defined(XR_RENDERING)

#include <common.h>
#include <glm/glm.hpp>
#include <array>

typedef int64_t XrTime;
typedef uint64_t XrSystemId;
struct XrSystemProperties;
struct XrViewConfigurationView;
struct XrView;

namespace PEngine
{

class Swapchain;
class Material;

class XRServer
{
    friend class RenderServer;
private:
	GPUHandle m_xrInstance = 0;
	GPUHandle m_debugUtilsMessenger = 0;
    XrSystemId m_systemID = 0;
	std::vector<XrSystemProperties> m_systemProperties;
	GPUHandle m_xrSession = 0;
    uint32_t m_sessionState = 0;
	std::vector<XrViewConfigurationView> m_viewConfigurationViews;
    GPUHandle m_referenceSpace = 0;
    GPUHandle m_fence = 0;
    GPUHandle m_commandBuffer = 0;
    GPUHandle m_framebuffer = 0;
    GPUHandle m_renderPass = 0;
    std::vector<std::shared_ptr<Material>> m_postProcessMats;
    std::vector<XrView> m_views;

    GPUHandle m_actionSet = 0;
    std::array<GPUHandle, 2> m_floatActions;
    std::array<GPUHandle, 2> m_buttonActions;
    GPUHandle m_handPoseAction = 0;
    std::array<GPUHandle, 2> m_handPaths;

    std::array<GPUHandle, 2> m_handPoseSpace;
    std::array<glm::mat4, 2> m_handPose;

public:
    DELETE_COPY_AND_MOVE(XRServer);
    XRServer();
    ~XRServer();

    GPUHandle GetSession();
    static glm::mat4 CreateProjectionMatrix(uint32_t eye, float near, float far);
    static glm::mat4 CreateViewMatrix(uint32_t eye);

private:
    void InitXRInstance();
    GPUHandle GetPhysicalDeviceForXR();
    std::vector<std::string> GetInstanceExtensions();
    std::vector<std::string> GetDeviceExtensions();
	void InitXRSession();
    bool InitViews();
    void InitActions();
    std::shared_ptr<Swapchain> CreateSwapchain();
    void FinishSetup();

    void Poll();
    void PollInputs(XrTime predictedTime);
    bool IsEnding() const;
    void RenderFrame();
    void RecordBindings();
};

}

#endif
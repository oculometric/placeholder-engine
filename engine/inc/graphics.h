#pragma once

#include <common.h>
#include <vector>
#include <string>
#include <glm/glm.hpp>
#include <array>
#include <optional>
#include <eventmanager.h>

#define VK_DEBUG

namespace PEngine
{

// Early forward definitions

class Mesh;
class Material;
class UniformBuffer;
class Texture;
class Shader;
struct Renderable;
#if defined(XR_RENDERING)
class XRServer;
#endif

//may combine canvas and button events into 1
	//honestly it doesn't matter because this is just a demo
enum class RenderServerEvents
{
	SCREEN_RESIZED
};

template class Dispatcher<RenderServerEvents>;

//Button Event 
class RenderEvent : public Event<RenderServerEvents>
{
public:

	RenderEvent() : Event<RenderServerEvents>(RenderServerEvents::SCREEN_RESIZED, "") {};

	template<typename T>
	RenderEvent(T type = RenderServerEvents::SCREEN_RESIZED, const std::string& name = "") : Event<RenderServerEvents>(type, name) {};
	virtual ~RenderEvent() = default;
};

/**
 * Encapsulates management of the window swapchain and its images which are presented to
 * the screen.
 * 
 * @author Cassette Costen
 */
class Swapchain
{
private:
#if !defined(XR_RENDERING)
	GPUHandle m_swapchain;		// Vulkan swapchain handle
#else
	std::array<GPUHandle, 4> m_swapchains;
#endif
	glm::u32vec2 m_extent;		// Size of the swapchain in pixels
	uint32_t m_format;			// Swapchain image format (usually B8G8R8A8_SRGB)
	uint32_t m_colourSpace;
	uint32_t m_imageCount;
	bool m_vsyncEnabled = true;
	// Array of Vulkan image handles for the images in the swapchain
	std::vector<GPUHandle> m_images;
	// Array of Vulkan image view handles, each of which corresponds to an image
	// in the previous array
	std::vector<GPUHandle> m_imageViews;

public:
	DELETE_COPY_AND_MOVE(Swapchain);
#if !defined(XR_RENDERING)
	Swapchain(const glm::u32vec2 extent, uint32_t imageCount, uint32_t format, uint32_t colourSpace);
#else
	Swapchain(const glm::u32vec2 extent);
#endif
	~Swapchain();

	/**
	 * @brief Finds and returns the preferred swapchain image format for this platform.
	 */
	static uint32_t GetSwapchainImageFormat();
	/**
	 * @brief Finds and returns the preferred depth texture format for this platform.
	 */
	static uint32_t GetDepthImageFormat();

	/**
	 * @brief Re-initialises the swapchain (and subresources) at a different extent. Must
	 * be called when the window is resized.
	 * 
	 * @param extent New size for the swapchain/framebuffer in pixels.
	 */
	void Resize(const glm::u32vec2 extent);
	/**
	 * @brief Re-initialises the swapchain (and subresources) with V-sync enabled/disabled.
	 * 
	 * @param enabled `true` if V-sync should be enabled, `false` for uncapped
	 * framerate.
	 */
	void EnableVsync(bool enabled);
	/**
	 * @brief Checks if V-sync is enabled for this swapchain.
	 * 
	 * @returns `true` if V-sync is enabled, `false` if the framerate is uncapped.
	 */
	bool GetVsync();
	/**
	 * @brief Queries the number of images available in the swapchain. Set after the swapchain
	 * is initialised, depends on platform and driver.
	 * 
	 * @returns Number of images available in the swapchain.
	 */
	uint32_t GetImageCount() const { return static_cast<uint32_t>(m_imageViews.size()); }
#if !defined(XR_RENDERING)
	/**
	 * @brief Fetches the image view handle which corresponds to a given image in the swapchain.
	 * 
	 * @param image Image index for which to retrieve the corresponding view.
	 * @returns Handle for the image view in question.
	 */
	GPUHandle GetImageView(uint32_t image) const { return m_imageViews[image]; }
	/**
	 * @brief Fetches the actual GPU handle of the swapchain resource.
	 * 
	 * @returns Vulkan VkSwapchainKHR handle.
	 */
	GPUHandle GetSwapchain() const { return m_swapchain; }
	/**
	 * @brief Queries the actual image format the swapchain was created with
	 * 
	 * @returns Image format
	 */
	uint32_t GetCurrentImageFormat() const { return m_format; }
#else
	/**
	 * @brief Queries the actual image format the swapchain was created with
	 * 
	 * @returns Image format
	 */
	uint32_t GetCurrentImageFormat() const { return m_format; }
	/**
	 * @brief Acquires a pair of image indices for the two XR swapchains.
	 * 
	 * @returns Pair of image indices, the first in reference to the colour
	 * swapchain, the second in reference to the depth swapchain.
	*/
	std::pair<uint32_t, uint32_t> AcquireImageIndices(uint32_t viewIndex);
	/**
	 * @brief Fetches the actual GPU handle of the swapchain resource.
	 * 
	 * @returns XrSwapchain handle.
	 */
	GPUHandle GetSwapchain(uint32_t index);
	/**
	 * @brief Fetches an image which backs the swapchain.
	 * 
	 * @returns VkImage handle.
	 */
	GPUHandle GetImage(uint32_t index, bool depthSwapchain, uint32_t view) const;
	/**
	 * @brief Fetches the image view handle which corresponds to a given image in the swapchain.
	 * 
	 * @param image Image index for which to retrieve the corresponding view.
	 * @returns Handle for the image view in question.
	 */
	GPUHandle GetImageView(uint32_t image, bool depthSwapchain, uint32_t view) const;
#endif
	/**
	 * @brief Gets the size of the swapchain (and framebuffers) in pixels. In normal
	 * execution, this will correspond to the size of the window (excluding title
	 * bar and other decoration).
	 * 
	 * @returns Size of the swapchain.
	 */
	glm::u32vec2 GetExtent() const { return m_extent; }

private:
	void CreateSwapchain();
	/**
	 * @brief Creates image views for each of the images in the swapchain. The images
	 * themselves are provided by Vulkan during creation of the swapchain.
	 */
	void CreateImageViews();
	void DestroyEverything();
};

/**
 * Encapsulates a render pass, including the framebuffers it will render into. May
 * be initialised as an independent render pass (i.e. for use as an offscreen render
 * pass for post-processing), or in correspondence with a swapchain.
 * 
 * @author Cassette Costen
 */
class RenderPass
{
private:
	// Vulkan GPU handle for the VkRenderPass
	GPUHandle m_renderPass = 0;
	// Array of VkFramebuffer GPU handles. Will be length 1 if initialised as an
	// off-screen render pass.
	std::vector<GPUHandle> m_framebuffers;
	// Texture which backs the colour attachment of the framebuffer, only created
	// if this is initialised as an off-screen render pass
	std::shared_ptr<Texture> m_screenTexture;
	// Texture which backs the depth attachment of the framebuffer(s)
	std::shared_ptr<Texture> m_depthTexture;
	// Size of the framebuffer and images in pixels
	glm::u32vec2 m_extent;
	// Pointer to a `Swapchain` object, if this render pass was initialised from
	// a swapchain
	std::shared_ptr<Swapchain> m_swapchain;

public:
	DELETE_COPY_AND_MOVE(RenderPass);
	RenderPass(std::shared_ptr<Swapchain> swapchain);
	RenderPass(glm::u32vec2 extent);
	~RenderPass();

	/**
	 * @brief Fetches the GPU handle.
	 * 
	 * @returns A VkRenderPass handle.
	 */
	GPUHandle GetHandle() const { return m_renderPass; }
	/**
	 * @brief Fetches one of the output textures written to by this render pass. Should
	 * only be called on non-swapchain render passes.
	 * 
	 * @param texture 0 for the screen texture, 1 for the depth texture.
	 * @returns Pointer referencing the texture in question.
	 */
	std::shared_ptr<Texture> GetImage(size_t texture) const;
	/**
	 * @brief Re-initialises the render pass (and texture resources) at a different extent.
	 * Must be called when the window is resized, and AFTER the swapchain has been
	 * resized.
	 * 
	 * @param extent New size for the render pass/framebuffer in pixels.
	 */
	void Resize(const glm::u32vec2 extent);
	/**
	 * @brief Emits rendering commands which start the render pass, and binds and clears
	 * framebuffers. Should only be called during as part of a
	 * `RenderServer::RecordRenderCommands` call stack. Other rendering commands cannot
	 * be issued until a render pass has had `Begin` called.
	 * 
	 * @param commandBuffer When using Vulkan, handle for a GPU command
	 * buffer object into which draw commands will be emitted.
	 * @param frameIndex Index of the frame being drawn; used for certain
	 * in-flight GPU resources such as framebuffers.
	 */
	void Begin(GPUHandle commandBuffer, uint32_t frameIndex) const;


private:
	/**
	 * @brief Frees allocated resources, specifically the framebuffer(s) and their backing
	 * textures.
	 */
	void DestroyResources();
	/**
	 * @brief Creates peripheral resources, specifically the framebuffer(s) and their backing
	 * textures.
	 */
	void CreateResources();
	/**
	 * @brief Constructs the render pass GPU resource - with Vulkan, a VkRenderPass.
	 */
	void CreateRenderPass();
};

/**
 * Handles initialisation and management of the rendering environment itself. `Init`
 * must be called before any other usage. The `Filesystem` singleton must be already
 * initalised before `Init` is called. Also manages the window on desktop platforms.
 * 
 * @author Cassette Costen
 */
class RenderServer
{
public:
	struct QueueFamilies
	{
		std::optional<uint32_t> m_graphicsFamily;
		std::optional<uint32_t> m_presentFamily;
	};

private:
	// Handle to the Vulkan rendering instance
	GPUHandle m_instance = 0;
	// Handle for the Vulkan physical device which was selected
	GPUHandle m_physicalDevice = 0;
	// Handle for the Vulkan logical device, used for API calls
	GPUHandle m_logicalDevice = 0;
	// Handle for the Vulkan graphics queue
	GPUHandle m_graphicsQueue = 0;
	// Handle for the Vulkan present queue (possibly the same as graphics)
	GPUHandle m_presentQueue = 0;
	// Stores the queue family indices for the current physical device
	QueueFamilies m_queueFamilyIndices;

	// Handle for the Vulkan command buffer pool
	GPUHandle m_commandPool = 0;
	// Handles for the Vulkan command buffers, one per frame-in-flight
	std::vector<GPUHandle> m_commandBuffers;

	// Handles for Vulkan synchronisation resources, one each per frame-
	// -in-flight

	std::vector<GPUHandle> m_imageAvailableSemaphores;
	std::vector<GPUHandle> m_renderFinishedSemaphores;
	std::vector<GPUHandle> m_inFlightFences;

	// Handle for the GLFW window
	GPUHandle m_window = 0;
	// Handle for the Vulkan/GLFW window surface
	GPUHandle m_surface = 0;
	// Number of frames which can be processed/queued concurrently
	uint32_t m_framesInFlight = 3;

#if defined(XR_RENDERING)
	// Object which manages OpenXR interface
	std::shared_ptr<XRServer> m_xrServer;
#endif

	// Object which manages the swapchain
	std::shared_ptr<Swapchain> m_swapchain;

	// Render pass which objects draw into
	std::shared_ptr<RenderPass> m_renderPass;
#if !defined(XR_RENDERING)
	// Render pass which draws into the swapchain
	std::shared_ptr<RenderPass> m_finalRenderPass;
#endif

	// Handle for Vulkan descriptor pool
	GPUHandle m_descriptorPool = 0;
	// Handle for scene descriptor set layout
	GPUHandle m_sceneDescriptorSetLayout = 0;
	// Handle for object descriptor set layout
	GPUHandle m_objectDescriptorSetLayout = 0;
	// Handle for the currently used pipeline layout
	GPUHandle m_currentPipelineLayout = 0;

	// Quad mesh used for full-screen rendering
	std::shared_ptr<Mesh> m_quadMesh;
	// Simple default material
	std::shared_ptr<Material> m_defaultMaterial;
	std::shared_ptr<UniformBuffer> m_splashUniforms;
	std::shared_ptr<Material> m_splashMaterial;
	// Default shader used for the default material
	std::shared_ptr<Shader> m_defaultShader;
	// Shader used for rendering sprite materials
	std::shared_ptr<Shader> m_textureShader;
// #if !defined(XR_RENDERING)
	// Material used for post-processing
	std::shared_ptr<Material> m_postProcessMaterial;
	std::shared_ptr<UniformBuffer> m_postProcessUniforms;
// #endif
	std::shared_ptr<Material> m_gizmoMaterial;
	std::shared_ptr<Mesh> m_gizmoMesh;

	std::shared_ptr<Shader> m_skyboxShader;
	std::shared_ptr<Mesh> m_skyboxCube;

	bool wantsVsyncUpdate = false;
	bool wantsVsync = true;
	bool wantsFullscreenUpdate = false;
	bool wantsFullscreen = false;

	bool m_wireframeDrawMode = false;

	//Sorry for intruding Cass, just needed a place to put test stuff
	std::shared_ptr<PEngine::Dispatcher<PEngine::RenderServerEvents>> m_dispatcher = nullptr;
	std::shared_ptr<RenderEvent> m_screenResizedEvent = nullptr;

	bool m_resizeEventTriggered = false;

public:
	DELETE_COPY_AND_MOVE(RenderServer);

	/**
	 * @brief Initialises the rendering server. Must be called before any render operations
	 * or window operations are called. Requires the `Logger` and `Filesystem`
	 * singletons to already be initialised.
	 * 
	 * @param splash_screen_path path to a splash screen image to be displayed when no scene
	 * is rendering.
	 * 
	 * @returns `true` if initialisation was successful, otherwise `false`.
	 */
	static bool Init(const std::string& splash_screen_path = "");
	/**
	 * @brief Shuts down the render server and frees all resources. All graphics resources,
	 * components, entites, and scenes MUST already be freed by this point in the
	 * program shutdown.
	 */
	static void Destroy();

	/**
	 * @brief Waits for the GPU to be idle. Will cause stutters if used every frame.
	 */
	static void WaitIdle();
	/**
	 * @brief Fetches the GPU instance.
	 * 
	 * @returns VkInstance handle.
	 */
	static GPUHandle GetInstance();
#if defined(XR_RENDERING)
	/**
	 * @brief Fetches the XR server.
	 * 
	 * @returns Shared pointer to the XR server.
	 */
	static std::shared_ptr<XRServer> GetXRServer();
	/**
	 * @brief Fetches the swapchain.
	 * 
	 * @returns Shared pointer to the swapchain being rendered to.
	 */
	static std::shared_ptr<Swapchain> GetSwapchain();
	/**
	 * @brief Fetches the actual graphics server instance. Be careful with her!
	 * 
	 * @returns Raw pointer to the graphics server.
	 */
	static RenderServer* GetServer();
	/**
	 * @brief Fetches the colour attachment of the intermediate render pass.
	 * 
	 * @returns Shared pointer to the texture for the output of the intermediate render pass.
	 */
	static std::shared_ptr<Texture> GetRenderPassOutput();
#endif
	/**
	 * @brief Fetches the GPU logical device.
	 * 
	 * @returns VkDevice handle.
	 */
	static GPUHandle GetDevice();
	/**
	 * @brief Fetches the GPU physical device.
	 * 
	 * @returns VkPhysicalDevice handle.
	 */
	static GPUHandle GetPhysicalDevice();
	/**
	 * @brief Fetches the GPU device queue families.
	 * 
	 * @returns QueueFamilies struct.
	 */
	static QueueFamilies GetQueueFamilyIndices();
	/**
	 * @brief Fetches the window surface handle.
	 * 
	 * @returns VkSurfaceKHR handle.
	 */
	static GPUHandle GetSurface();
	/**
	 * @brief Fetches the number of concurrently renderable frames.
	 * 
	 * @returns Number of in-flight frames.
	 */
	static uint32_t GetFramesInFlight();
	/**
	 * @brief Fetches the GPU graphics queue.
	 * 
	 * @returns GPU queue handle for graphics submissions.
	 */
	static GPUHandle GetGraphicsQueue();
	/**
	 * @brief Fetches the GPU descriptor pool handle for creation of
	 * uniform buffer descriptor sets.
	 * 
	 * @returns VkDescriptorPool handle.
	 */
	static GPUHandle GetDescriptorPool();
	/**
	 * @brief Fetches descriptor set layout for set 0, aka the scene
	 * uniform buffer.
	 * 
	 * @returns VkDescriptorSetLayout handle.
	 */
	static GPUHandle GetSceneDescriptorSetLayout();
	/**
	 * @brief Fetches descriptor set layout for set 1, aka the per-object
	 * uniform buffer.
	 * 
	 * @returns VkDescriptorSetLayout handle.
	 */
	static GPUHandle GetObjectDescriptorSetLayout();
	/**
	 * @brief Fetches GPU command pool handle for allocating new command buffers.
	 * 
	 * @returns VkCommandPool handle.
	 */
	static GPUHandle GetCommandPool();
	/**
	 * @brief Fetches the currently in use pipeline layout.
	 * 
	 * @returns VkPipelineLayout handle.
	 */
	static GPUHandle GetPipelineLayout();
	/**
	 * @brief Sets the current pipeline layout, which will be used with subsequent
	 * draw calls.
	 * 
	 * @param pipelineLayout New VkPipelineLayout to use from now on.
	 */
	static void SetPipelineLayout(GPUHandle pipelineLayout);
	/**
	 * @brief Gets the default off-screen render pass, needed for pipeline creation.
	 * 
	 * @returns VkRenderPass handle.
	 */
	static GPUHandle GetRenderPass();
	/**
	 * @brief Fetches the pre-loaded quad mesh, useful for testing and drawing full
	 * screen quads.
	 * 
	 * @returns `Mesh` resource object containing a single quad.
	 */
	static std::shared_ptr<Mesh> GetQuadMesh();
	/**
	 * @brief Fetches the shader loaded for use with sprite rendering.
	 * 
	 * @returns `Texture` resource object containing a simple unlit shader
	 * with a texture binding.
	 */
	static std::shared_ptr<Shader> GetTextureShader();
	/**
	 * @brief Fetches a renderable for drawing gizmos.
	 * 
	 * @returns `Renderable` containing the material and mesh for rendering
	 * gizmos.
	 */
	static Renderable GetGizmo();
	/**
	 * @brief Fetches the shader used for rendering skyboxes.
	 * 
	 * @returns Skybox shader.
	 */
	static std::shared_ptr<Shader> GetSkyboxShader();
	/**
	 * @brief Fetches the mesh used for rendering skyboxes.
	 * 
	 * @returns Skybox cube mesh.
	 */
	static std::shared_ptr<Mesh> GetSkyboxCube();

	/**
	 * @brief Checks whether the GLFW window has had the close button pressed.
	 * 
	 * @returns `true` if the window needs to close, otherwise `false`.
	 */
	static bool ShouldWindowClose();
	/**
	 * @brief Fetches the GLFW window handle.
	 * 
	 * @returns GLFWwindow* handle.
	 */
	static GPUHandle GetWindow();
	/**
	 * @brief Queries the current size of the framebuffer.
	 * 
	 * @returns Size of the framebuffer in pixels.
	 */
	static glm::u32vec2 GetWindowSize();
	/**
	 * @brief Updates the title of the window via GLFW.
	 * 
	 * @param title New title for the window.
	 */
	static void SetWindowTitle(std::string title);

	/**
	 * @brief Checks if V-sync is enabled.
	 * 
	 * @returns `true` if V-sync is enabled, or `false` if the framerate
	 * is uncapped.
	 */
	static bool GetVsyncEnabled();
	/**
	 * @brief Enables/disables V-sync.
	 * 
	 * @param `true` to enable V-sync, or `false` to uncap the framerate.
	 */
	static void SetVsyncEnabled(bool enabled);
	/**
	 * @brief Checks if the window is fullscreen.
	 * 
	 * @returns Whether the window is fullscreen.
	 */
	static bool GetFullscreen();
	/**
	 * @brief Enables/disables fullscreen.
	 * 
	 * @param `true` to use fullscreen, or `false` to use windowed mode.
	 */
	static void SetFullscreen(bool enabled);
	/**
	 * @brief Checks if wireframe draw mode is enabled.
	 * 
	 * @param `true` if the engine is rendering in wireframe mode, `false`
	 * for standard draw mode.
	 */
	static bool GetDrawWireframe();
	/**
	 * @brief Sets whether wireframe draw mode is enabled.
	 * 
	 * @param `true` if the engine should render in wireframe mode, `false`
	 * for standard draw mode.
	 */
	static void SetDrawWireframe(bool wireframe);
	/**
	 * @brief Generates, submits, and presents a frame's worth of rendering
	 * commands. Also flips the framebuffer automatically.
	 */
	static void RenderFrame();

	static std::shared_ptr<Dispatcher<RenderServerEvents>> GetDispatcher();
	static std::shared_ptr<RenderEvent> GetRenderEvent();
	static void TriggerResizeEvent();

private:
	RenderServer(bool& initSuccess, const std::string& splash_screen_path);
	~RenderServer();

	/**
	 * @brief Initialises the rendering environment, using Vulkan as the API.
	 * 
	 * @returns `true` if successful, otherwise `false`.
	 */
	bool InitRenderer();

	void InitVulkanInstance();
	void InitDevice();
	void InitDescriptorPool();
	void InitCommandPool();
	void InitSyncObjects();

	/**
	 * @brief Initialises the GLFW window.
	 * 
	 * @returns Toggle for whether the window should fill the monitor borderless.
	 */
	void CreateGLFWWindow(bool fullscreen);

	/**
	 * @brief Initialises ImGui.
	 */
	void InitImGui();

	/**
	 * @brief Enables/disables V-sync.
	 * 
	 * @param `true` to enable V-sync, or `false` to uncap the framerate.
	 */
	void SetVsyncEnabledInternal(bool enabled);
	/**
	 * @brief Enables/disables fullscreen.
	 * 
	 * @param `true` to use fullscreen, or `false` to use windowed mode.
	 */
	void SetFullscreenInternal(bool enabled);

	/**
	 * @brief Updates the textures bound to the post-process material. Necessary
	 * after a framebuffer resize.
	 */
	void UpdatePostProcessTextures();

#if defined(XR_RENDERING)
public:
#endif
	/**
	 * @brief Records commands for rendering a frame, to a command buffer. This calls down
	 * a chain of draw commands (via scene, component, drawable, mesh, material, 
	 * shader, etc) to populate the command buffer for rendering to the screen.
	 * 
	 * @param commandBuffer When using Vulkan, handle for a GPU command
	 * buffer object into which draw commands will be emitted.
	 * @param frameIndex Index of the frame being drawn; used for certain
	 * in-flight GPU resources such as descriptor sets and framebuffers.
	 */
	void RecordRenderCommands(GPUHandle commandBuffer, uint32_t frameIndex) const;
#if defined(XR_RENDERING)
private:
#endif
};

/**
 * @brief Internal function which queries Vulkan memory types to find the appropriate one
 * for a given buffer or image memory type and properties.
 * 
 * @param typeBits VkMemoryTypeBits from a memory requirement query.
 * @param properties VkMemoryProperties for the memory block.
 * @returns Vulkan memory type index to be used.
 */
uint32_t FindMemoryType(const uint32_t typeBits, const uint32_t properties);

/**
 * Encapsulates a GPU mesh resource.
 * 
 * @author Cassette Costen
 */
class Mesh
{
public:
	/**
	 * Describes a mesh vertex. Matches shader definition for vertex inputs.
	 */
	struct Vertex
	{
		glm::vec4 position;
		glm::vec4 colour;
		glm::vec4 normal;
		glm::vec4 tangent;
		glm::vec2 uv;
	};

private:
	// GPU vertex buffer handle
	GPUHandle m_vertexBuffer = 0;
	// GPU handle for vertex buffer backing memory
	GPUHandle m_vertexBufferMemory = 0;
	// GPU index buffer handle
	GPUHandle m_indexBuffer = 0;
	// GPU handle for index buffer backing memory
	GPUHandle m_indexBufferMemory = 0;
	// Number of indices in the mesh, used when issuing draw commands
	uint32_t m_indexCount;

public:
	DELETE_COPY_AND_MOVE(Mesh);
	Mesh(std::vector<Vertex> vertices, std::vector<uint16_t> indices);
	~Mesh();

	/**
	 * @brief Loads a mesh, in Wavefront OBJ format, from the specified path.
	 * 
	 * @param path Path to the OBJ file.
	 * @returns Newly initialised `Mesh`, or `nullptr` if the file could not
	 * be loaded.
	 */
	static std::shared_ptr<Mesh> LoadOBJ(std::string path);

	/**
	 * @brief Emits rendering commands which bind this mesh's vertex and index buffers,
	 * and causes them to be drawn. Should only be called during as part of a
	 * `RenderServer::RecordRenderCommands` call stack.
	 * 
	 * @param commandBuffer When using Vulkan, handle for a GPU command
	 * buffer object into which draw commands will be emitted.
	 * @param frameIndex Index of the frame being drawn; used for certain
	 * in-flight GPU resources such as descriptor sets.
	 */
	void Draw(GPUHandle commandBuffer, uint32_t frameIndex) const;
};

enum TextureType
{
	TEXTURE_TYPE_SRGBA,		// Standard colour texture
	TEXTURE_TYPE_DEPTH,		// Texture which will be used as a depth attachment
	TEXTURE_TYPE_SWAPCHAIN	// Texture which will be used as a swapchain image
};

/**
 * Encapsulates a GPU image texture resource. Can be one of several simple types,
 * standard colour (SRGBA), depth, or swapchain (usually BGRA).
 * 
 * @author Cassette Costen
 */
class Texture
{
private:
	// Handle to GPU VkImage resource
	GPUHandle m_texture = 0;
	// Handle to GPU VkImageView (onto the whole image) resource
	GPUHandle m_imageView = 0;
	// Handle to GPU-local memory which backs the image
	GPUHandle m_memory = 0;
	// Handle to the sampler used for this texture
	GPUHandle m_sampler = 0;
	// Size of the texture in pixels
	glm::u32vec2 m_extent;
	// Type of the texture, determines texture type and behaviour of image view
	TextureType m_type;
	// Current layout of the texture. Probably only relevant for Vulkan
	uint32_t m_layout;
	// Sampler filtering mode
	bool filter_linear = true;
	// Sampler addressing mode
	bool address_repeat = true;

public:
	DELETE_COPY_AND_MOVE(Texture);
	Texture(std::vector<glm::u8vec4> data, glm::u32vec2 extent);
	Texture(glm::u32vec2 extent, TextureType type);
	~Texture();

	/**
	 * @brief Loads a texture from the specified path. Image type is inferred from the
	 * file extension.
	 * 
	 * @param path Path to the image file.
	 * @returns Newly initialised `Texture`, or `nullptr` if the file could not
	 * be loaded.
	 */
	static std::shared_ptr<Texture> LoadImage(std::string path);

	/**
	 * @brief Fetches the VkImageView allocated for this texture.
	 * 
	 * @returns GPU handle for the image.
	 */
	GPUHandle GetView() const { return m_imageView; }
	/**
	 * @brief Fetches the sampler allocated for this texture.
	 * 
	 * @returns GPU handle for the sampler.
	 */
	GPUHandle GetSampler() const { return m_sampler; }
	/**
	 * @brief Fetches the size of the texture in pixels.
	 * 
	 * @returns Size of the texture.
	 */
	glm::ivec2 GetSize() const { return glm::ivec2(m_extent); }
	/**
	 * @brief Switches the filtering mode of the sampler, only if necessary.
	 * 
	 * @param linear `true` to use linear interpolation, `false` to use
	 * nearest interpolation.
	 */
	void SetFiltering(bool linear);
	/**
	 * @brief Switches the addressing mode of the sampler, only if necessary.
	 * 
	 * @param repeat `true` to use repeat addressing, `false` to use edge
	 * clamp.
	 */
	void SetRepeat(bool repeat);
	/**
	 * @brief Transitions the GPU image to a different layout for use in certain
	 * image pipeline situations. Intended for internal use.
	 * 
	 * @param newLayout New VkImageLayout to transition to.
	 */
	void TransitionToLayout(uint32_t newLayout);
	/**
	 * @brief Clears the GPU image using a specified clear value. May only be executed
	 * while a command buffer is being recorded.
	 * 
	 * @param commandBuffer Command buffer to enter commands into.
	 * @param clearValue Clear value to use if this is a colour image.
	 */
	void Clear(GPUHandle commandBuffer, glm::vec4 clearValue);

private:
	/**
	 * @brief Creates the image from parameters and allocates memory for it.
	 */
	void CreateImage();
	/**
	 * @brief Creates the sampler from parameters.
	 */
	void CreateSampler();
};

/**
 * Encapsulates GPU shader module resources. Reflection of shader information is not
 * currently supported.
 * 
 * @author Cassette Costen
 */
class Shader
{
private:
	// Vertex shader module GPU handle
	GPUHandle m_vertModule = 0;
	// Fragment shader module GPU handle
	GPUHandle m_fragModule = 0;
	// VkPipelineLayout GPU handle, linking descriptor set layouts
	GPUHandle m_pipelineLayout = 0;
	// Descriptor set layout of descriptor set 2, for use with materials
	GPUHandle m_descriptorSetLayout = 0;
	// Size of the uniform buffer, for creation of `UniformBuffer`s
	size_t m_uniformSize;

public:
	DELETE_COPY_AND_MOVE(Shader);
	Shader(std::string compiledPathBase, size_t uniformBufferSize, size_t textureBindings);
	~Shader();

	/**
	 * @brief Fetches the VkDescriptorSetLayout GPU object for descriptor set 2 (i.e. the
	 * material-/shader-specific descriptor set).
	 * 
	 * @returns VkDescriptorSetLayout GPU handle for set 2.
	 */
	GPUHandle GetDescriptorSetLayout() const { return m_descriptorSetLayout; }
	/**
	 * @brief Fetches the expected size of the descriptor-set-2 uniform buffer.
	 * 
	 * @returns Size of the uniform buffer in bytes. 
	 */
	size_t GetUniformBufferSize() const { return m_uniformSize; }
	/**
	 * @brief Builds a GPU pipeline object from some specified parameters and internal
	 * shader modules.
	 * 
	 * @param backfaceCull `true` if backface culling should be used, `false` if no 
	 * culling should be applied.
	 * @param drawWireframe `true` if wireframe drawing should be used, `false` if 
	 * solid drawing should be used.
	 * @param depthWriteEnable `true` if depth writing should be enabled.
	 * @param depthTestEnable `true` if depth testing should be enabled. The less-than
	 * comparison operation is used.
	 * @param renderPass Handle to the VkRenderPass to be used for pipeline creation.
	 * This pipeline will only be able to render with a compatible pipeline.
	 * @returns VkPipeline GPU handle.
	 */
	GPUHandle CreatePipeline(bool backfaceCull, bool drawWireframe, bool depthWriteEnable, bool depthTestEnable, GPUHandle renderPass);

	/**
	 * @brief Emits rendering commands which bind this shader's pipeline layout. Should only
	 * be called during as part of a `RenderServer::RecordRenderCommands` call stack.
	 * 
	 * @param commandBuffer When using Vulkan, handle for a GPU command
	 * buffer object into which draw commands will be emitted.
	 * @param frameIndex Index of the frame being drawn; used for certain
	 * in-flight GPU resources such as descriptor sets.
	 */
	void Bind(GPUHandle commandBuffer, uint32_t frameIndex) const;
};

/**
 * Conceptualises a surface material for rendering meshes, linking the shader
 * modules with the rendering pipeline, uniform values, and texture bindings.
 * 
 * @author Cassette Costen
 */
class Material
{
private:
	// Shader being used for rendering this material
	std::shared_ptr<Shader> m_shader;
	// Pipeline handle containing GPU parameters such as backface culling, wireframe,
	// and depth configuration
	GPUHandle m_pipeline = 0;
	GPUHandle m_debugPipeline = 0;
	bool m_wireframeAllowed = true;
	// Material-specific (descriptor set 2) uniform buffer
	std::shared_ptr<UniformBuffer> m_uniforms;

public:
	DELETE_COPY_AND_MOVE(Material);
	Material(std::shared_ptr<Shader> shader, bool backfaceCull, bool drawWireframe, bool depthWriteEnable, bool depthTestEnable, std::shared_ptr<RenderPass> renderPass = nullptr);
	~Material();

	/**
	 * @brief Returns the uniform buffer in order for the user to modify the shader parameters
	 * and texture bindings.
	 * 
	 * @returns Pointer to the material uniform buffer.
	 */
	std::shared_ptr<UniformBuffer> GetUniforms() const { return m_uniforms; }

	/**
	 * @brief Emits rendering commands which bind the material uniform buffer. Should only
	 * be called during as part of a `RenderServer::RecordRenderCommands` call stack.
	 * 
	 * @param commandBuffer When using Vulkan, handle for a GPU command
	 * buffer object into which draw commands will be emitted.
	 * @param frameIndex Index of the frame being drawn; used for certain
	 * in-flight GPU resources such as descriptor sets.
	 */
	void Bind(GPUHandle commandBuffer, uint32_t frameIndex) const;
};

/**
 * Encapsulates uniform buffers (and texture bindings) for GPU rendering. Handles
 * all necessary GPU resources to achieve this.
 * 
 * @author Cassette Costen
 */
class UniformBuffer
{
private:
	// Vulkan descriptor sets (one per frame-in-flight) which bind textures and
	// uniform buffers to a descriptor set layout
	std::vector<GPUHandle> m_descriptorSets;
	// Uniform buffers (one per descriptor set) which store the uniform values on
	// the GPU
	std::vector<std::pair<GPUHandle, GPUHandle>> m_buffers;
	// Index of the descriptor set to which this uniform buffer corresponds
	uint32_t m_setIndex;
	// CPU-visible buffer which can be written to as needed, which is mirrored to
	// the GPU during rendering
	std::vector<uint8_t> m_liveUniformBuffer;
	// List of textures in use by the uniform buffer (i.e. bound to the descriptor
	// sets)
	std::unordered_map<uint32_t, std::shared_ptr<Texture>> m_textures;

public:
	DELETE_COPY_AND_MOVE(UniformBuffer);
	UniformBuffer(uint32_t descriptorSetIndex, GPUHandle descriptorSetLayout, size_t uniformBufferSize);
	~UniformBuffer();

	/**
	 * @brief Gets a pointer to the raw CPU-accessible uniform buffer, freely writeable by
	 * the program, although the buffer size must be respected.
	 * 
	 * @returns Void pointer to the start of the uniform buffer.
	 */
	void* GetBuffer() { return m_liveUniformBuffer.data(); }
	/**
	 * @brief Fetches the size of the uniform buffer.
	 * 
	 * @returns Size of the uniform buffer in bytes.
	 */
	size_t GetSize() const { return m_liveUniformBuffer.size(); }
	/**
	 * @brief Binds a specified texture to a particular descriptor set binding. Only
	 * combined image sampler bindings are supported.
	 * 
	 * @param binding The descriptor set binding index. Must match that specified in
	 * the shader.
	 */
	void SetTexture(uint32_t binding, const std::shared_ptr<Texture> texture);
#if defined(XR_RENDERING)
	/**
	 * @brief Binds a specified GPU texture handle to a particular descriptor set binding.
	 * 
	 * @param binding The descriptor set binding index. Must match that specified in
	 * the shader.
	 */
	void SetTextureRaw(uint32_t binding, const GPUHandle texture);
#endif

	/**
	 * @brief Emits rendering commands which update the on-GPU uniform buffer and bind 
	 * the matching descriptor set. Should only be called during as part of a
	 * `RenderServer::RecordRenderCommands` call stack.
	 * 
	 * @param commandBuffer When using Vulkan, handle for a GPU command
	 * buffer object into which draw commands will be emitted.
	 * @param frameIndex Index of the frame being drawn; used for certain
	 * in-flight GPU resources such as descriptor sets.
	 */
	void Bind(GPUHandle commandBuffer, uint32_t frameIndex) const;
};

/**
 * Encapsulates a renderable element, consisting of a model and a surface material.
 * 
 * @author Cassette Costen
 */
struct Renderable
{
	// Model to be rendered
	std::shared_ptr<Mesh> m_mesh;
	// Material to be used for the model
	std::shared_ptr<Material> m_material;

	/**
	 * @brief Emits rendering commands which bind the material and the mesh vertex
	 * & index buffers, and draws them. Should only be called during as part
	 * of a `RenderServer::RecordRenderCommands` call stack.
	 * 
	 * @param commandBuffer When using Vulkan, handle for a GPU command
	 * buffer object into which draw commands will be emitted.
	 * @param frameIndex Index of the frame being drawn; used for certain
	 * in-flight GPU resources such as descriptor sets.
	 */
	void BindAndDraw(GPUHandle commandBuffer, uint32_t frameIndex) const;
};

/**
 * Mirrors the per-scene (or per-camera) uniform buffer, held in descriptor set 0.
 * 
 * @author Cassette Costen
 */
struct SceneUniforms
{
	// Matrix which takes the geometry from world to view/camera space
	glm::mat4 m_worldToView;
	// Matrix which takes the geometry from view/camera space to clip/NDC space
	glm::mat4 m_viewToClip;
	// Size of the framebuffer being rendered into
	glm::vec2 m_viewportSize;
	// Time since the engine initialised
	float m_time;
};

/**
 * Mirrors the per-object (or per-instance) uniform buffer, held in descriptor set 1.
 * 
 * @author Cassette Costen
 */
struct ObjectUniforms
{
	// Matrix which takes the geometry from model space to world space
	glm::mat4 m_modelToWorld;
};

}
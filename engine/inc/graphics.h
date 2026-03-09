#pragma once

#include <common.h>
#include <vector>
#include <string>
#include <glm/glm.hpp>
#include <array>

namespace PEngine
{

// Early forward definitions

class Mesh;
class Material;
class UniformBuffer;
class Texture;
class Shader;

/**
 * Encapsulates management of the window swapchain and its images which are presented to
 * the screen.
 * 
 * @author Cassette Costen
 */
class Swapchain
{
private:
	GPUHandle m_surface;		// Vulkan window surface handle
	GPUHandle m_createInfo;		// Vulkan swapchain create info, cached to reduce code reuse
	GPUHandle m_swapchain;		// Vulkan swapchain handle
	glm::u32vec2 m_extent;		// Size of the swapchain in pixels
	uint32_t m_format;			// Swapchain image format (usually B8G8R8A8_SRGB)
	// Vulkan queues used for graphics and presentation
	std::array<uint32_t, 2> m_queueFamilies;
	// Array of Vulkan image handles for the images in the swapchain
	std::vector<GPUHandle> m_images;
	// Array of Vulkan image view handles, each of which corresponds to an image
	// in the previous array
	std::vector<GPUHandle> m_imageViews;

public:
	DELETE_COPY_AND_MOVE(Swapchain);
	Swapchain(const glm::u32vec2 extent, const GPUHandle surface, uint32_t graphicsQueue, uint32_t presentQueue, uint32_t imageCount, uint32_t format, uint32_t colourSpace);
	~Swapchain();

	/**
	 * Finds and returns the preferred swapchain image format for this platform.
	 */
	static uint32_t GetSwapchainImageFormat();
	/**
	 * Finds and returns the preferred depth texture format for this platform.
	 */
	static uint32_t GetDepthImageFormat();

	/**
	 * Re-initialises the swapchain (and subresources) at a different extent. Must
	 * be called when the window is resized.
	 * 
	 * @param extent New size for the swapchain/framebuffer in pixels.
	 */
	void Resize(const glm::u32vec2 extent);
	/**
	 * Queries the number of images available in the swapchain. Set after the swapchain
	 * is initialised, depends on platform and driver.
	 * 
	 * @returns Number of images available in the swapchain.
	 */
	uint32_t GetImageCount() const { return static_cast<uint32_t>(m_imageViews.size()); }
	/**
	 * Fetches the image view handle which corresponds to a given image in the swapchain.
	 * 
	 * @param image Image index for which to retrieve the corresponding view.
	 * @returns Handle for the image view in question.
	 */
	GPUHandle GetImageView(uint32_t image) const { return m_imageViews[image]; }
	/**
	 * Fetches the actual GPU handle of the swapchain resource.
	 * 
	 * @returns Vulkan VkSwapchainKHR handle.
	 */
	GPUHandle GetSwapchain() const { return m_swapchain; }
	/**
	 * Gets the size of the swapchain (and framebuffers) in pixels. In normal
	 * execution, this will correspond to the size of the window (excluding title
	 * bar and other decoration).
	 * 
	 * @returns Size of the swapchain.
	 */
	glm::u32vec2 GetExtent() const { return m_extent; }

private:
	/**
	 * Creates image views for each of the images in the swapchain. The images
	 * themselves are provided by Vulkan during creation of the swapchain.
	 */
	void CreateImageViews();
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
	 * Fetches the GPU handle.
	 * 
	 * @returns A VkRenderPass handle.
	 */
	GPUHandle GetHandle() const { return m_renderPass; }
	/**
	 * Re-initialises the render pass (and texture resources) at a different extent.
	 * Must be called when the window is resized, and AFTER the swapchain has been
	 * resized.
	 * 
	 * @param extent New size for the render pass/framebuffer in pixels.
	 */
	void Resize(const glm::u32vec2 extent);
	/**
	 * Emits rendering commands which start the render pass, and binds and clears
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
	 * Frees allocated resources, specifically the framebuffer(s) and their backing
	 * textures.
	 */
	void DestroyResources();
	/**
	 * Creates peripheral resources, specifically the framebuffer(s) and their backing
	 * textures.
	 */
	void CreateResources();
	/**
	 * Constructs the render pass GPU resource - with Vulkan, a VkRenderPass.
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
private:
	// TODO: documentation here....
	GPUHandle m_instance = 0;
	GPUHandle m_physicalDevice = 0;
	GPUHandle m_logicalDevice = 0;
	GPUHandle m_graphicsQueue = 0;
	GPUHandle m_presentQueue = 0;

	GPUHandle m_commandPool = 0;
	std::vector<GPUHandle> m_commandBuffers;

	std::vector<GPUHandle> m_imageAvailableSemaphores;
	std::vector<GPUHandle> m_renderFinishedSemaphores;
	std::vector<GPUHandle> m_inFlightFences;

	GPUHandle m_window = 0;
	GPUHandle m_surface = 0;
	uint32_t m_framesInFlight = 3;
	std::shared_ptr<Swapchain> m_swapchain;

	std::shared_ptr<RenderPass> m_renderPass;

	GPUHandle m_descriptorPool = 0;
	GPUHandle m_sceneDescriptorSetLayout = 0;
	GPUHandle m_objectDescriptorSetLayout = 0;
	GPUHandle m_currentPipelineLayout = 0;

	std::shared_ptr<Mesh> m_quadMesh;
	std::shared_ptr<Material> m_defaultMaterial;
	std::shared_ptr<Shader> m_defaultShader;
	std::shared_ptr<Shader> m_textureShader;

public:
	DELETE_COPY_AND_MOVE(RenderServer);

	static bool Init();
	static void Destroy();

	static void WaitIdle();
	static GPUHandle GetDevice();
	static GPUHandle GetPhysicalDevice();
	static uint32_t GetFramesInFlight();
	static GPUHandle GetGraphicsQueue();
	static GPUHandle GetDescriptorPool();
	static GPUHandle GetSceneDescriptorSetLayout();
	static GPUHandle GetObjectDescriptorSetLayout();
	static GPUHandle GetCommandPool();
	static GPUHandle GetPipelineLayout();
	static void SetPipelineLayout(GPUHandle pipelineLayout);
	static GPUHandle GetRenderPass();
	static std::shared_ptr<Mesh> GetQuadMesh();
	static std::shared_ptr<Shader> GetTextureShader();

	static bool ShouldWindowClose();
	static GPUHandle GetWindow();
	static glm::u32vec2 GetWindowSize();
	static void SetWindowTitle(std::string title);

	static void RenderFrame();

private:
	RenderServer(bool& initSuccess);
	~RenderServer();

	bool InitRenderer();

	void RecordRenderCommands(GPUHandle commandBuffer, uint32_t frameIndex) const;
};

uint32_t FindMemoryType(const uint32_t typeBits, const uint32_t properties);

class Mesh
{
public:
	struct Vertex
	{
		glm::vec4 position;
		glm::vec4 colour;
		glm::vec4 normal;
		glm::vec4 tangent;
		glm::vec2 uv;
	};

private:
	GPUHandle m_vertexBuffer = 0;
	GPUHandle m_vertexBufferMemory = 0;
	GPUHandle m_indexBuffer = 0;
	GPUHandle m_indexBufferMemory = 0;
	uint32_t m_indexCount;

public:
	DELETE_COPY_AND_MOVE(Mesh);
	Mesh(std::vector<Vertex> vertices, std::vector<uint16_t> indices);
	~Mesh();

	static std::shared_ptr<Mesh> LoadOBJ(std::string path);

	void Draw(GPUHandle commandBuffer, uint32_t frameIndex) const;
};

enum TextureType
{
	TEXTURE_TYPE_SRGBA,
	TEXTURE_TYPE_DEPTH,
	TEXTURE_TYPE_SWAPCHAIN
};

class Texture
{
private:
	GPUHandle m_texture = 0;
	GPUHandle m_imageView = 0;
	GPUHandle m_memory = 0;
	GPUHandle m_sampler = 0;
	glm::u32vec2 m_extent;
	TextureType m_type;
	uint32_t m_layout;
	bool filter_linear = true;
	bool address_repeat = true;

public:
	DELETE_COPY_AND_MOVE(Texture);
	Texture(std::vector<glm::u8vec4> data, glm::u32vec2 extent);
	Texture(glm::u32vec2 extent, TextureType type);
	~Texture();

	static std::shared_ptr<Texture> LoadImage(std::string path);

	GPUHandle GetView() const { return m_imageView; }
	GPUHandle GetSampler() const { return m_sampler; }
	void SetFiltering(bool linear);
	void SetRepeat(bool repeat);
	void TransitionToLayout(uint32_t newLayout);

private:
	void CreateImage();
	void CreateSampler();
};

class Shader
{
private:
	GPUHandle m_vertModule = 0;
	GPUHandle m_fragModule = 0;
	GPUHandle m_pipelineLayout = 0;
	GPUHandle m_descriptorSetLayout = 0;
	size_t m_uniformSize;

public:
	DELETE_COPY_AND_MOVE(Shader);
	Shader(std::string compiledPathBase, size_t uniformBufferSize, size_t textureBindings);
	~Shader();

	GPUHandle GetDescriptorSetLayout() const { return m_descriptorSetLayout; }
	size_t GetUniformBufferSize() const { return m_uniformSize; }
	GPUHandle CreatePipeline(bool backfaceCull, bool drawWireframe, bool depthWriteEnable, bool depthTestEnable);

	void Bind(GPUHandle commandBuffer, uint32_t frameIndex) const;
};

class Material
{
private:
	std::shared_ptr<Shader> m_shader;
	GPUHandle m_pipeline = 0;
	std::shared_ptr<UniformBuffer> m_uniforms;

public:
	DELETE_COPY_AND_MOVE(Material);
	Material(std::shared_ptr<Shader> shader, bool backfaceCull, bool drawWireframe, bool depthWriteEnable, bool depthTestEnable);
	~Material();

	std::shared_ptr<UniformBuffer> GetUniforms() const { return m_uniforms; }

	void Bind(GPUHandle commandBuffer, uint32_t frameIndex) const;
};

class UniformBuffer
{
private:
	std::vector<GPUHandle> m_descriptorSets;
	std::vector<std::pair<GPUHandle, GPUHandle>> m_buffers;
	uint32_t m_setIndex;
	std::vector<uint8_t> m_liveUniformBuffer;
	std::unordered_map<uint32_t, std::shared_ptr<Texture>> m_textures;

public:
	DELETE_COPY_AND_MOVE(UniformBuffer);
	UniformBuffer(uint32_t descriptorSetIndex, GPUHandle descriptorSetLayout, size_t uniformBufferSize);
	~UniformBuffer();

	void* GetBuffer() { return m_liveUniformBuffer.data(); }
	size_t GetSize() const { return m_liveUniformBuffer.size(); }
	void SetTexture(uint32_t binding, const std::shared_ptr<Texture> texture);

	void Bind(GPUHandle commandBuffer, uint32_t frameIndex) const;
};

struct Renderable
{
	std::shared_ptr<Mesh> m_mesh;
	std::shared_ptr<Material> m_material;

	void BindAndDraw(GPUHandle commandBuffer, uint32_t frameIndex) const;
};

struct SceneUniforms
{
	glm::mat4 m_worldToView;
	glm::mat4 m_viewToClip;
	glm::vec2 m_viewportSize;
	float m_time;
};

struct ObjectUniforms
{
	glm::mat4 m_modelToWorld;
};

}
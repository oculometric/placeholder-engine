#pragma once

#include <common.h>
#include <vector>
#include <string>
#include <glm/glm.hpp>
#include <array>


namespace PEngine
{

typedef void* GPUHandle;

class Mesh;
class Material;
class UniformBuffer;
class Texture;
class Shader;

class Swapchain
{
private:
	GPUHandle surface;
	GPUHandle create_info;
	GPUHandle swapchain;
	glm::u32vec2 extent;
	uint32_t format;
	std::array<uint32_t, 2> queue_families;
	std::vector<GPUHandle> images;
	std::vector<GPUHandle> image_views;

public:
	DELETE_COPY_AND_MOVE(Swapchain);
	Swapchain(const glm::u32vec2 _extent, const GPUHandle _surface, uint32_t graphics_queue, uint32_t present_queue, uint32_t image_count, uint32_t _format, uint32_t colour_space);
	~Swapchain();

	static uint32_t getSwapchainImageFormat();
	static uint32_t getDepthImageFormat();

	void resize(const glm::u32vec2 _extent);
	uint32_t getImageCount() const { return static_cast<uint32_t>(image_views.size()); }
	GPUHandle getImageView(uint32_t image) const { return image_views[image]; }
	GPUHandle getSwapchain() const { return swapchain; }
	glm::u32vec2 getExtent() const { return extent; }

private:
	void createImageViews();
};

class RenderPass
{
private:
	GPUHandle render_pass = 0;
	std::vector<GPUHandle> framebuffers;
	Texture* screen_texture = nullptr;
	Texture* depth_texture = nullptr;
	glm::u32vec2 extent;
	Swapchain* swapchain = nullptr;

public:
	DELETE_COPY_AND_MOVE(RenderPass);
	RenderPass(Swapchain* _swapchain);
	RenderPass(glm::u32vec2 _extent);
	~RenderPass();

	void resize(const glm::u32vec2 _extent);
	void begin(GPUHandle command_buffer, uint32_t frame_index) const;
	GPUHandle getHandle() const { return render_pass; }

private:
	void destroyResources();
	void createResources();
	void createRenderPass();
};

class RenderServer
{
private:
	GPUHandle instance = 0;
	GPUHandle physical_device = 0;
	GPUHandle logical_device = 0;
	GPUHandle graphics_queue = 0;
	GPUHandle present_queue = 0;

	GPUHandle command_pool = 0;
	std::vector<GPUHandle> command_buffers;

	std::vector<GPUHandle> image_available_semaphores;
	std::vector<GPUHandle> render_finished_semaphores;
	std::vector<GPUHandle> in_flight_fences;

	GPUHandle window = 0;
	GPUHandle surface = 0;
	uint32_t MAX_FRAMES_IN_FLIGHT = 3;
	Swapchain* swapchain = nullptr;

	RenderPass* render_pass = nullptr;

	GPUHandle descriptor_pool = 0;
	GPUHandle scene_descriptor_set_layout = 0;
	GPUHandle object_descriptor_set_layout = 0;
	GPUHandle current_pipeline_layout = 0;

	UniformBuffer* scene_uniforms = nullptr;
	UniformBuffer* test_object_uniform_buffer = nullptr;
	Mesh* quad_mesh = nullptr;
	Material* default_material = nullptr;
	Shader* default_shader = nullptr;

	Mesh* asha_mesh = nullptr;
	Texture* asha_texture = nullptr;

public:
	DELETE_COPY_AND_MOVE(RenderServer);

	static bool init();
	static void destroy();

	static GPUHandle getDevice();
	static GPUHandle getPhysicalDevice();
	static uint32_t getFramesInFlight();
	static GPUHandle getGraphicsQueue();
	static GPUHandle getDescriptorPool();
	static GPUHandle getSceneDescriptorSetLayout();
	static GPUHandle getObjectDescriptorSetLayout();
	static GPUHandle getCommandPool();
	static GPUHandle getPipelineLayout();
	static GPUHandle getRenderPass();
	static void setPipelineLayout(GPUHandle pipeline_layout);

	static bool shouldWindowClose();
	static GPUHandle getWindow();
	static glm::u32vec2 getWindowSize();
	static void setWindowTitle(std::string title);

	static void renderFrame();

private:
	RenderServer(bool& init_success);
	~RenderServer();

	bool initRenderer();

	void recordRenderCommands(GPUHandle command_buffer, uint32_t frame_index) const;
};

uint32_t findMemoryType(const uint32_t type_bits, const uint32_t properties);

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
	GPUHandle vertex_buffer = 0;
	GPUHandle vertex_buffer_memory = 0;
	GPUHandle index_buffer = 0;
	GPUHandle index_buffer_memory = 0;
	uint32_t index_count;

public:
	DELETE_COPY_AND_MOVE(Mesh);
	Mesh(std::vector<Vertex> vertices, std::vector<uint16_t> indices);
	~Mesh();

	static Mesh* loadOBJ(std::string path);

	void draw(GPUHandle command_buffer, uint32_t frame_index) const;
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
	GPUHandle texture = 0;
	GPUHandle image_view = 0;
	GPUHandle memory = 0;
	GPUHandle sampler = 0;
	glm::u32vec2 extent;
	TextureType type;
	uint32_t layout;

public:
	DELETE_COPY_AND_MOVE(Texture);
	Texture(std::vector<glm::u8vec4> data, glm::u32vec2 _extent);
	Texture(glm::u32vec2 _extent, TextureType _type);
	~Texture();

	static Texture* loadImage(std::string path);

	GPUHandle getView() const { return image_view; }
	GPUHandle getSampler() const { return sampler; }
	void transitionToLayout(uint32_t new_layout);

private:
	void createImage();
};

class Shader
{
private:
	GPUHandle vert_module = 0;
	GPUHandle frag_module = 0;
	GPUHandle pipeline_layout = 0;
	GPUHandle descriptor_set_layout = 0;
	size_t uniform_size;

public:
	DELETE_COPY_AND_MOVE(Shader);
	Shader(std::string compiled_path_base, size_t uniform_buffer_size, size_t texture_bindings);
	~Shader();

	GPUHandle getDescriptorSetLayout() const { return descriptor_set_layout; }
	size_t getUniformBufferSize() const { return uniform_size; }
	GPUHandle createPipeline(bool backface_cull, bool draw_wireframe, bool depth_write_enable, bool depth_test_enable);

	void bind(GPUHandle command_buffer, uint32_t frame_index) const;
};

class Material
{
private:
	Shader* shader;
	GPUHandle pipeline;
	UniformBuffer* uniforms;

public:
	DELETE_COPY_AND_MOVE(Material);
	Material(Shader* _shader, bool backface_cull, bool draw_wireframe, bool depth_write_enable, bool depth_test_enable);
	~Material();

	UniformBuffer* getUniforms() const { return uniforms; }

	void bind(GPUHandle command_buffer, uint32_t frame_index) const;
};

class UniformBuffer
{
private:
	std::vector<GPUHandle> descriptor_sets;
	std::vector<std::pair<GPUHandle, GPUHandle>> buffers;
	uint32_t set_index;
	std::vector<uint8_t> live_uniform_buffer;

public:
	DELETE_COPY_AND_MOVE(UniformBuffer);
	UniformBuffer(uint32_t descriptor_set_index, GPUHandle descriptor_set_layout, size_t uniform_buffer_size);
	~UniformBuffer();

	void* getBuffer() { return live_uniform_buffer.data(); }
	size_t getSize() const { return live_uniform_buffer.size(); }
	void setTexture(uint32_t binding, const Texture* texture);

	void bind(GPUHandle command_buffer, uint32_t frame_index) const;
};

struct Renderable
{
	Mesh* mesh = nullptr;
	Material* material = nullptr;

	void bindAndDraw(GPUHandle command_buffer, uint32_t frame_index) const;
};

struct SceneUniforms
{
	glm::mat4 world_to_view;
	glm::mat4 view_to_clip;
	glm::vec2 viewport_size;
	float time;
};

struct ObjectUniforms
{
	glm::mat4 model_to_world;
};

}
#pragma once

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
	Swapchain(const glm::u32vec2 _extent, const GPUHandle _surface, uint32_t graphics_queue, uint32_t present_queue, uint32_t image_count, uint32_t _format, uint32_t colour_space);
	~Swapchain();

	static uint32_t getSwapchainImageFormat();
	static uint32_t getDepthImageFormat();

	void resize(const glm::u32vec2 _extent);
	uint32_t getImageCount() { return static_cast<uint32_t>(image_views.size()); }
	GPUHandle getImageView(uint32_t image) { return image_views[image]; }
	glm::u32vec2 getExtent() { return extent; }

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
	Mesh* quad_mesh = nullptr;
	Material* default_material = nullptr;

public:
	static void init();
	static void destroy();

	static GPUHandle getDevice();
	static GPUHandle getPhysicalDevice();
	static uint32_t getFramesInFlight();
	static GPUHandle getDescriptorPool();
	static GPUHandle getPipelineLayout();

	static void renderFrame();

private:
	RenderServer();
	~RenderServer();
};

uint32_t findMemoryType(const uint32_t type_bits, const uint32_t properties);

class Mesh
{
public:
	struct Vertex
	{
		glm::vec4 position;
		glm::vec4 normal;
		glm::vec4 colour;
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
	Mesh(std::vector<Vertex> vertices, std::vector<uint16_t> indices);
	~Mesh();

	// TODO: mesh loading from OBJ
	//static void loadOBJ(std::string path);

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
	glm::u32vec2 extent;
	TextureType type;
	uint32_t layout;

public:
	// TODO: texture loading from memory/file
	//Texture(std::vector<glm::vec4> data, glm::u32vec2 _extent);
	Texture(glm::u32vec2 _extent, TextureType _type);
	~Texture();

	//static void loadPNG(std::string path);

	GPUHandle getView() const { return image_view; }
	//void transitionToLayout(uint32_t new_layout);
};

// TODO: shader (2)
class Shader
{
private:
public:
};

// TODO: material (4)
class Material
{
private:
public:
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
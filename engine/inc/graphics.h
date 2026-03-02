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

	void resize(const glm::u32vec2 _extent);
	uint32_t getImageCount() { return static_cast<uint32_t>(image_views.size()); }

private:
	void createImageViews();
};

class RenderPass
{

};

class RenderServer
{
private:
	GPUHandle instance;
	GPUHandle physical_device;
	GPUHandle logical_device;
	GPUHandle graphics_queue;
	GPUHandle present_queue;

	GPUHandle command_pool;
	std::vector<GPUHandle> command_buffers;

	std::vector<GPUHandle> image_available_semaphores;
	std::vector<GPUHandle> render_finished_semaphores;
	std::vector<GPUHandle> in_flight_fences;

	GPUHandle window;
	GPUHandle surface;
	uint32_t MAX_FRAMES_IN_FLIGHT = 3;
	Swapchain* swapchain;

	RenderPass* render_pass;

	GPUHandle descriptor_pool;
	GPUHandle scene_descriptor_set_layout;
	GPUHandle object_descriptor_set_layout;

	Mesh* quad_mesh;
	Material* default_material;

public:
	static void init();
	static void destroy();

	static GPUHandle getDevice();

	static void renderFrame();

private:
	RenderServer();
	~RenderServer() = default;
};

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
	GPUHandle vertex_buffer;
	GPUHandle index_buffer;

public:
	Mesh(std::vector<Vertex> vertices, std::vector<uint16_t> indices) { };
	~Mesh();

	static void loadOBJ(std::string path);

	void draw(GPUHandle command_buffer);
};

class Texture
{
private:
	GPUHandle texture;

public:
	Texture(std::vector<glm::vec4> data) { };
	~Texture();

	static void loadPNG(std::string path);
};

class Shader
{
private:
public:
};

class Material
{
private:
public:
	void bind(GPUHandle command_buffer);
};

class UniformBuffer
{
public:
	void bind(GPUHandle command_buffer);
};

struct Renderable
{
	Mesh* mesh;
	Material* material;

	void bindAndDraw(GPUHandle command_buffer);
};

}
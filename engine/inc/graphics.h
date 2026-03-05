#pragma once

#include <vector>
#include <string>
#include <glm/glm.hpp>
#include "logger.h"

namespace PEngine
{

typedef void* GPUHandle;
class Mesh;
class Material;

class Swapchain
{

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
	static bool init();
	static void destroy();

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
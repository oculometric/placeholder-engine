#version 450

layout(set = 0, binding = 0) uniform SceneUniforms
{
	mat4 world_to_view;
	mat4 view_to_clip;
	vec2 viewport_size;
	float time;
} scene;

layout(set = 1, binding = 0) uniform ObjectUniforms
{
	mat4 model_to_world;
} object;

layout(set = 2, binding = 0) uniform MaterialUniforms
{
	vec4 colour;
	bool use_canvas;
} material;

struct Frag
{
	vec4 position;
	vec4 colour;
	vec4 normal;
	vec4 tangent;
	vec2 uv;
};

layout(location = 0) in vec4 in_position;
layout(location = 1) in vec4 in_colour;
layout(location = 2) in vec4 in_normal;
layout(location = 3) in vec4 in_tangent;
layout(location = 4) in vec2 in_uv;

layout(location = 0) out Frag frag;

void main()
{
	frag.colour = in_colour;
	frag.normal = in_normal.xyzw;
	frag.tangent = vec4(in_tangent.xyz, 1);
	frag.uv = in_uv;
	if (material.use_canvas)
	{
		frag.position = vec4(in_position.xyz, 1);
		gl_Position = vec4((frag.position.xy + object.model_to_world[3].xy) / (scene.viewport_size / 2.0f) * vec2(1, -1), 0, 1);
	}
	else
	{
		frag.position = object.model_to_world * vec4(in_position.xyz, 1);
		gl_Position = scene.view_to_clip * scene.world_to_view * frag.position;
	}
}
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

layout(location = 0) in Frag frag;

layout(location = 0) out vec4 out_colour;

layout(set = 2, binding = 1) uniform sampler2D regular_atlas;
layout(set = 2, binding = 2) uniform sampler2D bold_atlas;

void main()
{
	vec4 col = vec4(0,0,0,0);
	if (frag.normal.x < 0.5f)
		col = texture(regular_atlas, vec2(frag.uv.x, 1.0f - frag.uv.y));
	else
		col = texture(bold_atlas, vec2(frag.uv.x, 1.0f - frag.uv.y));
    if (col.r < 0.5f)
        discard;
	out_colour = vec4(frag.colour.rgb, 1);
}
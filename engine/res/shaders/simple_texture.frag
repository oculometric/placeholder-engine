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

layout(set = 2, binding = 1) uniform sampler2D albedo;

void main()
{
	vec4 col = texture(albedo, vec2(frag.uv.x, frag.uv.y));
    if (col.a < 0.5f)
        discard;
	out_colour = vec4(col.rgb * frag.colour.rgb, 1);
}
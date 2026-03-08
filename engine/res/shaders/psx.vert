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

vec4 snap(vec4 value)
{
    vec2 snapping_value = vec2(scene.viewport_size) * 0.25f;
    vec2 rounding = value.xy / value.w;
    vec2 snapped = round(rounding * snapping_value) / snapping_value;
    snapped *= value.w;
    return vec4(snapped, value.z, value.w);
}

void main()
{
	frag.position = object.model_to_world * vec4(in_position.xyz, 1);
	frag.colour = in_colour;
	frag.normal = vec4(normalize((object.model_to_world * vec4(in_normal.xyz, 0)).xyz), 0);
	frag.tangent = vec4(normalize((object.model_to_world * vec4(in_tangent.xyz, 0)).xyz), 0);
	frag.uv = in_uv;
	gl_Position = snap(scene.view_to_clip * scene.world_to_view * frag.position);
}
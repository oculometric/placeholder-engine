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
	vec3 colour;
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

layout(set = 2, binding = 1) uniform sampler2D screen_tex;


vec3 computeBarrelDistortedPosition(vec2 centered_uv, float strength, float square_fraction, float mask_width)
{
	float d = length(centered_uv);
	vec2 distorted_uv = (centered_uv * (1.0f + (d * d * square_fraction * strength) + (d * d * d * d * (1.0f - square_fraction) * strength))) / (1.0f + (strength * 0.85f));

	vec2 mask2 = clamp((abs(distorted_uv) - (1.0f - mask_width)) / mask_width, 0, 1);
	float mask = (mask2.x + mask2.y) - (abs(mask2.x) * abs(mask2.y));

	return vec3(distorted_uv, mask);
}

void main()
{
//    vec3 barrel_uv = computeBarrelDistortedPosition(frag.uv * 2.0f - 1.0f, 0.1f, 0.8f, 0.04f);
//    vec2 distorted_uv = (barrel_uv.xy - 1.0f) / 2.0f;
//    if (barrel_uv.z > 0)
//        out_colour = vec4(0, 0, 0, 1);
//    else
//    {
//        vec3 colour = texture(screen_tex, distorted_uv).rgb;
//        // very subtle chromatic aberration
//        vec2 uv_offset = 2.0f / vec2(textureSize(screen_tex, 0));
//        vec3 left_colour = texture(screen_tex, distorted_uv + vec2(uv_offset.x, 0)).rgb;
//        vec3 right_colour = texture(screen_tex, distorted_uv - vec2(uv_offset.x, 0)).rgb;
//        colour = (1.0f * colour) + (0.2f * left_colour * vec3(2, 0, 0)) + (0.2f * right_colour * vec3(0, 0, 2));
//
//        // reduce contrast
//        const float contrast = 0.98f;
//        colour = 1.0f - ((1.0f - colour) * contrast);
//
//        // TODO: rgb noise
//
//        // line distortions
//        float line = barrel_uv.y * 92.0f;
//        if ((round(line) - line) < 0.0f)
//            colour *= vec3(0.9f, 0.95f, 0.9f);
//
//        out_colour = vec4(colour, 1);
//    }
    vec3 colour = texture(screen_tex, frag.uv).rgb;
    out_colour = vec4(colour, 1);
}

//void main()
//{
//	vec3 barrel_uv = computeBarrelDistortedPosition(frag.uv * 2.0f - 1.0f, 0.1f, 0.8f, 0.04f);
//	vec2 distorted_uv = (barrel_uv.xy - 1.0f) / 2.0f;
//	if (barrel_uv.z > 0)
//		out_colour = vec4(0, 0, 0, 1);
//	else
//	{
//		vec3 colour = texture(screen_tex, distorted_uv).rgb;
//		// very subtle chromatic aberration
//		vec2 uv_offset = 2.0f / vec2(textureSize(screen_tex, 0));
//		vec3 left_colour = texture(screen_tex, distorted_uv + vec2(uv_offset.x, 0)).rgb;
//		vec3 right_colour = texture(screen_tex, distorted_uv - vec2(uv_offset.x, 0)).rgb;
//		colour = (1.0f * colour) + (0.2f * left_colour * vec3(2, 0, 0)) + (0.2f * right_colour * vec3(0, 0, 2));
//
//		// reduce contrast
//		const float contrast = 0.98f;
//		colour = 1.0f - ((1.0f - colour) * contrast);
//
//		// TODO: rgb noise
//
//		// line distortions
//		float line = barrel_uv.y * 92.0f;
//		if ((round(line) - line) < 0.0f)
//			colour *= vec3(0.9f, 0.95f, 0.9f);
//
//		out_colour = vec4(colour, 1);
//	}
//}
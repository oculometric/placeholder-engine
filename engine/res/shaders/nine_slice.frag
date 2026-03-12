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

layout(set = 2, binding = 1) uniform sampler2D atlas;

void main()
{
	vec2 quad_size = frag.tangent.xy;
	vec2 atlas_size = vec2(textureSize(atlas, 0));
	vec2 pixels_one_third = atlas_size / 3.0f;
	vec2 pixels_two_third = pixels_one_third * 2.0f;
	vec2 pixel_coord = frag.uv * quad_size;

	// figure out which region of the atlas we should be drawing
	int region_x = 0;
	int region_y = 0;
	if (quad_size.x <= pixels_two_third.x)
	{
		if (frag.uv.x < 0.5f) region_x = 0;
		else                  region_x = 2;
	}
	else
	{
		if (pixel_coord.x < pixels_one_third.x)      region_x = 0;
		else if (pixel_coord.x > pixels_two_third.x) region_x = 2;
		else                                         region_x = 1;
	}

	if (quad_size.y <= pixels_two_third.y)
	{
		if (frag.uv.y < 0.5f) region_y = 0;
		else                  region_y = 2;
	}
	else
	{
		if (pixel_coord.y < pixels_one_third.y)      region_y = 0;
		else if (pixel_coord.y > pixels_two_third.y) region_y = 2;
		else                                         region_y = 1;
	}

	// apply border toggles
	bool top_border    = frag.normal.x > 0.5f;
	bool bottom_border = frag.normal.y > 0.5f;
	bool left_border   = frag.normal.z > 0.5f;
	bool right_border  = frag.normal.w > 0.5f;
	if (region_x == 0 && !left_border)        region_x = 1;
	else if (region_x == 2 && !right_border)     region_x = 1;
	if (region_y == 0 && !top_border)         region_y = 1;
	else if (region_y == 2 && !bottom_border) region_y = 1;
	
	// figure out our UV within the quadrant
	vec2 uv;
	switch (region_x)
	{
		case 0: uv.x = pixel_coord.x; break;
		case 1: uv.x = pixels_one_third.x + mod(pixel_coord.x, pixels_one_third.x); break;
		case 2: uv.x = (pixel_coord.x - quad_size.x) + atlas_size.x; break;
	}
	switch (region_y)
	{
		case 0: uv.y = pixel_coord.y; break;
		case 1: uv.y = pixels_one_third.y + mod(pixel_coord.y, pixels_one_third.y); break;
		case 2: uv.y = (pixel_coord.y - quad_size.y) + atlas_size.y; break;
	}
	uv /= atlas_size;

	vec4 col = texture(atlas, uv);

    if (col.a < 0.5f)
        discard;
	out_colour = vec4(col.rgb * frag.colour.rgb, 1);
}
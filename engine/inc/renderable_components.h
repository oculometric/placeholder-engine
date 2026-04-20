#pragma once

#include <entity.h>
#include <graphics.h>
#include <ui_rendering.h>

namespace PEngine
{

/**
 * Component class which provides mesh rendering functionality.
 *
 * @author Cassette Costen
 */
class MeshRendererComponent : public Component
{
private:
	// Holds information about the mesh and material
	Renderable m_renderable;
	// Stores object-specific uniforms - i.e. the model-to-world matrix
	std::shared_ptr<UniformBuffer> m_objectUniforms;

public:
	void Start() override;
	~MeshRendererComponent() override = default;

	/**
	 * @brief Updates the mesh used when rendering the component. If
	 * `nullptr` is supplied, the component will not render at all.
	 *
	 * @param mesh New mesh to be drawn when rendering.
	 */
	void SetMesh(std::shared_ptr<Mesh> mesh);
	/**
	 * @brief Updates the material used when rendering the component. If
	 * `nullptr` is supplied, the component will not render at all.
	 *
	 * @param material New material to be applied when rendering.
	 */
	void SetMaterial(std::shared_ptr<Material> material);

	/**
	 * @brief Issues draw commands needed to render the component. Should
	 * only be called during as part of a `RenderServer::RecordRenderCommands`
	 * call stack.
	 *
	 * @param commandBuffer When using Vulkan, handle for a GPU command
	 * buffer object into which draw commands will be emitted.
	 * @param frameIndex Index of the frame being drawn; used for certain
	 * in-flight GPU resources such as descriptor sets.
	 */
	void Draw(GPUHandle commandBuffer, uint32_t frameIndex) override;
};

/**
 * Component class which provides sprite rendering functionality. Very
 * similar to `MeshRendererComponent`, except only the texture to be used
 * is exposed externally to simplify usage.
 *
 * @author Cassette Costen
 */
class SpriteRendererComponent : public Component
{
private:
	// Holds information about the mesh and material
	Renderable m_renderable;
	// Stores object-specific uniforms - i.e. the model-to-world matrix
	std::shared_ptr<UniformBuffer> m_objectUniforms;

public:
	void Start() override;
	~SpriteRendererComponent() override = default;

	/**
	 * @brief Updates the sprite texture used when rendering the component.
	 * If `nullptr` is supplied, the component will render as a black or
	 * transparent quad.
	 *
	 * @param texture New sprite texture to be drawn when rendering.
	 */
	void SetTexture(std::shared_ptr<Texture> texture);

	/**
	 * @brief Issues draw commands needed to render the component. Should
	 * only be called during as part of a `RenderServer::RecordRenderCommands`
	 * call stack.
	 *
	 * @param commandBuffer When using Vulkan, handle for a GPU command
	 * buffer object into which draw commands will be emitted.
	 * @param frameIndex Index of the frame being drawn; used for certain
	 * in-flight GPU resources such as descriptor sets.
	 */
	void Draw(GPUHandle commandBuffer, uint32_t frameIndex) override;
};

/**
 * Component class which handles placing a camera into the virtual
 * environment.
 *
 * @author Cassette Costen
 */
class CameraComponent : public Component
{
public:
	float m_fov = 60.0f;		// Vertical field of view in degrees
	float m_nearClip = 0.01f;	// Distance to the near clipping plane
	float m_farClip = 100.0f;	// Distance to the far clipping plane

private:
	// Stores scene/camera-specific uniforms
	std::shared_ptr<UniformBuffer> m_sceneUniforms;

public:
	void Start() override;
	~CameraComponent() override = default;

	/**
	 * @brief Issues draw commands needed to render the scene from
	 * this camera's perspective, by binding the camera's scene
	 * uniform buffer for use from this point onward. This should be
	 * called on exactly one camera in the scene per frame, and it should
	 * be called before any other components are drawn. Should
	 * only be called during as part of a `RenderServer::RecordRenderCommands`
	 * call stack.
	 *
	 * @param commandBuffer When using Vulkan, handle for a GPU command
	 * buffer object into which draw commands will be emitted.
	 * @param frameIndex Index of the frame being drawn; used for certain
	 * in-flight GPU resources such as descriptor sets.
	 */
	void Bind(GPUHandle commandBuffer, uint32_t frameIndex) const;

	float GetFOV() const;
	void SetFOV(const float newFOV);

	float GetNearClip() const;
	void SetNearClip(const float newNearClip);

	float GetFarClip() const;
	void SetFarClip(const float newFarClip);

};

/**
 * Component class providing basic world-space text rendering.
 *
 * @author Cassette Costen
 */
class SimpleTextComponent : public Component
{
private:
	// Text generator encapsulating font and mesh generation
	std::shared_ptr<TextGenerator> m_generator;
	// Stores object-specific uniforms - i.e. the model-to-world matrix
	std::shared_ptr<UniformBuffer> m_objectUniforms;
	std::string m_text = "Hello, World!";
	bool m_italic = false;
	bool m_bold = false;
	TextGenerator::TextAlign m_alignment = TextGenerator::ALIGN_LEFT;
	glm::vec3 m_colour = { 1, 1, 1 };

public:
	void Start() override;
	~SimpleTextComponent() override = default;

	/**
	 * @brief Updates the mesh to show the specified text.
	 *
	 * @param text String of characters to be displayed.
	 */
	void SetText(const std::string& text);
	/**
	 * @brief Updates the appearance parameters of the text.
	 *
	 * @param italic Enables/disables italicisation of the text.
	 * @param bold Enables/disables bolding of the text.
	 * @param colour The colour for the text.
	 * @param characterSpacing Horizontal and vertical spacing to be applied between characters.
	 */
	void SetAppearance(bool italic, bool bold, glm::vec3 colour, glm::ivec2 characterSpacing);
	/**
	 * @brief Updates the alignment of the text relative to
	 * its transform origin.
	 *
	 * @param align Which align mode to use.
	 */
	void SetAlignment(TextGenerator::TextAlign align);
	/**
	 * @brief Updates the font used to display the text.
	 *
	 * @param font New font to use for display.
	 */
	void SetFont(std::shared_ptr<Font> font);

	/**
	 * @brief Issues draw commands needed to render the component. Should
	 * only be called during as part of a `RenderServer::RecordRenderCommands`
	 * call stack.
	 *
	 * @param commandBuffer When using Vulkan, handle for a GPU command
	 * buffer object into which draw commands will be emitted.
	 * @param frameIndex Index of the frame being drawn; used for certain
	 * in-flight GPU resources such as descriptor sets.
	 */
	void Draw(GPUHandle commandBuffer, uint32_t frameIndex) override;

private:
	void UpdateMesh();
};

}

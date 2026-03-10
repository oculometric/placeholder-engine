#pragma once

#include <entity.h>
#include <graphics.h>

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
	void Draw(GPUHandle commandBuffer, uint32_t frameIndex) const;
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
	void Draw(GPUHandle commandBuffer, uint32_t frameIndex) const;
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
};

}

#pragma once

#include <entity.h>
#include <graphics.h>

namespace PEngine
{

class MeshRendererComponent : public Component
{
private:
	Renderable m_renderable;
	std::shared_ptr<UniformBuffer> m_objectUniforms;

public:
	void Start() override;

	void SetMesh(std::shared_ptr<Mesh> mesh);
	void SetMaterial(std::shared_ptr<Material> material);

	void Draw(GPUHandle commandBuffer, uint32_t frameIndex) const;
};

class SpriteRendererComponent : public Component
{
private:
	Renderable m_renderable;
	std::shared_ptr<UniformBuffer> m_objectUniforms;

public:
	void Start() override;

	void SetTexture(std::shared_ptr<Texture> texture);

	void Draw(GPUHandle commandBuffer, uint32_t frameIndex) const;
};

class CameraComponent : public Component
{
public:
	float m_fov = 60.0f;
	float m_nearClip = 0.01f;
	float m_farClip = 100.0f;

private:
	std::shared_ptr<UniformBuffer> m_sceneUniforms;

public:
	void Start() override;

	void Bind(GPUHandle commandBuffer, uint32_t frameIndex) const;
};

}

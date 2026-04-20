#include <renderable_components.h>
#include <scene.h>
#include <engine.h>
#if defined(XR_RENDERING)
#include <xr_graphics.h>
#endif

#include <glm/gtc/matrix_transform.hpp>

using namespace PEngine;
using namespace std;

void MeshRendererComponent::Start()
{
	m_objectUniforms = make_shared<UniformBuffer>(1, RenderServer::GetObjectDescriptorSetLayout(), sizeof(ObjectUniforms));
}

void MeshRendererComponent::SetMesh(shared_ptr<Mesh> mesh)
{
	m_renderable.m_mesh = mesh;
}

void MeshRendererComponent::SetMaterial(shared_ptr<Material> material)
{
	m_renderable.m_material = material;
}

void MeshRendererComponent::Draw(GPUHandle commandBuffer, uint32_t frameIndex)
{
	ObjectUniforms* uniforms = reinterpret_cast<ObjectUniforms*>(m_objectUniforms->GetBuffer());
	if (!GetEntity())
		return;
	auto transform_comp = GetEntity()->GetComponent<Transform>();
	uniforms->m_modelToWorld = transform_comp->GetWorldTransformMatrix();
	m_objectUniforms->Bind(commandBuffer, frameIndex);
	m_renderable.BindAndDraw(commandBuffer, frameIndex);
}


void SpriteRendererComponent::Start()
{
	m_objectUniforms = make_shared<UniformBuffer>(1, RenderServer::GetObjectDescriptorSetLayout(), sizeof(ObjectUniforms));
	m_renderable.m_mesh = RenderServer::GetQuadMesh();
	m_renderable.m_material = make_shared<Material>(RenderServer::GetTextureShader(), true, false, true, true);
}

void SpriteRendererComponent::SetTexture(shared_ptr<Texture> texture)
{
	m_renderable.m_material->GetUniforms()->SetTexture(1, texture);
}

void SpriteRendererComponent::Draw(GPUHandle commandBuffer, uint32_t frameIndex)
{
	ObjectUniforms* uniforms = reinterpret_cast<ObjectUniforms*>(m_objectUniforms->GetBuffer());
	if (!GetEntity())
		return;
	auto transform_comp = GetEntity()->GetComponent<Transform>();
	uniforms->m_modelToWorld = transform_comp->GetWorldTransformMatrix();
	m_objectUniforms->Bind(commandBuffer, frameIndex);
	m_renderable.BindAndDraw(commandBuffer, frameIndex);
}


void CameraComponent::Start()
{
	m_sceneUniforms = make_shared<UniformBuffer>(0, RenderServer::GetSceneDescriptorSetLayout(), sizeof(SceneUniforms));
}

void CameraComponent::Bind(GPUHandle commandBuffer, uint32_t frameIndex) const
{
	SceneUniforms* uniforms = reinterpret_cast<SceneUniforms*>(m_sceneUniforms->GetBuffer());
	if (!GetEntity())
		return;
	// TODO: get engine time since start
	uniforms->m_time = 0;
	glm::u32vec2 windowSize = RenderServer::GetWindowSize();
	uniforms->m_viewportSize = glm::vec2{ static_cast<float>(windowSize.x), static_cast<float>(windowSize.y) };
#if !defined(XR_RENDERING)
	uniforms->m_viewToClip = glm::perspective(glm::radians(m_fov), uniforms->m_viewportSize.x / uniforms->m_viewportSize.y, m_nearClip, m_farClip);
	uniforms->m_viewToClip[1][1] *= -1.0f;
#else
	uniforms->m_viewToClip = XRServer::CreateProjectionMatrix(frameIndex, m_nearClip, m_farClip);
#endif
	auto transform_comp = GetEntity()->GetComponent<Transform>();
#if !defined(XR_RENDERING)
	uniforms->m_worldToView = glm::inverse(transform_comp->GetWorldTransformMatrix());
#else
	uniforms->m_worldToView = glm::inverse(transform_comp->GetWorldTransformMatrix() * XRServer::CreateViewMatrix(frameIndex));
#endif
	m_sceneUniforms->Bind(commandBuffer, frameIndex);
}

float CameraComponent::GetFOV() const
{
	return m_fov;
}

void CameraComponent::SetFOV(const float newFOV)
{
	m_fov = newFOV;
}

float CameraComponent::GetNearClip() const
{
	return m_nearClip;
}

void CameraComponent::SetNearClip(const float newNearClip)
{
	m_nearClip = newNearClip;
}

float CameraComponent::GetFarClip() const
{
	return m_farClip;
}

void CameraComponent::SetFarClip(const float newFarClip)
{
	m_farClip = newFarClip;
}



void SimpleTextComponent::Start()
{
	m_generator = make_shared<TextGenerator>();
	m_objectUniforms = make_shared<UniformBuffer>(1, RenderServer::GetObjectDescriptorSetLayout(), sizeof(ObjectUniforms));
	SetText("Hello, World!");
}

void SimpleTextComponent::SetText(const string& text)
{
	if (!m_generator)
		return;
	m_text = text;
	UpdateMesh();
}

void SimpleTextComponent::SetAppearance(bool italic, bool bold, glm::vec3 colour, glm::ivec2 characterSpacing)
{
	m_italic = italic;
	m_bold = bold;
	m_colour = colour;
	m_generator->SetCharacterSpacing(characterSpacing);
	UpdateMesh();
}

void SimpleTextComponent::SetAlignment(TextGenerator::TextAlign align)
{
	m_alignment = align;
	UpdateMesh();
}

void SimpleTextComponent::SetFont(shared_ptr<Font> font)
{
	m_generator->SetFont(font);
	UpdateMesh();
}

void SimpleTextComponent::Draw(GPUHandle commandBuffer, uint32_t frameIndex)
{
	ObjectUniforms* uniforms = reinterpret_cast<ObjectUniforms*>(m_objectUniforms->GetBuffer());
	if (!GetEntity())
		return;
	auto transform_comp = GetEntity()->GetComponent<Transform>();
	uniforms->m_modelToWorld = transform_comp->GetWorldTransformMatrix();
	m_objectUniforms->Bind(commandBuffer, frameIndex);
	m_generator->Draw(commandBuffer, frameIndex, true);
}

void SimpleTextComponent::UpdateMesh()
{
	m_generator->ResetMesh();
	m_generator->AddText({ 0, 0 }, m_text, m_colour, m_alignment, m_bold, m_italic);
	m_generator->FinaliseMesh();
}


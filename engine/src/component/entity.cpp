#include "entity.h"
#include "scene.h"

using namespace PEngine;

const glm::vec3 Transform::k_XNormal = glm::vec3(1.0f, 0.0f, 0.0f);
const glm::vec3 Transform::k_ZNormal = glm::vec3(0.0f, 1.0f, 0.0f);
const glm::vec3 Transform::k_YNormal = glm::vec3(0.0f, 0.0f, 1.0f);

void Transform::Update(float deltatime) 
{
	if (m_localTransformChangedFlag)
	{
		RebuildLocalTransformMatrix();
		RebuildWorldTransformMatrix();
		FlagChildren();
	}
	if (m_worldTransformChangedFlag)
	{
		RebuildWorldTransformMatrix();
		FlagChildren();
	}
}

void Transform::Translate(glm::vec3 translator)
{
	m_position += translator;
	m_localTransformChangedFlag = true;
}

void Transform::SetPosition(glm::vec3 translator)
{
	m_position = translator;
	m_localTransformChangedFlag = true;
}

void Transform::Rotate(glm::vec3 rotator)
{
	m_rotation += rotator;
	m_localTransformChangedFlag = true;
}

void Transform::SetOrientation(glm::vec3 rotator)
{
	m_rotation = rotator;
	m_localTransformChangedFlag = true;
}

void Transform::ChangeScale(glm::vec3 scalar)
{
	m_scale += scalar;
	m_localTransformChangedFlag = true;
}

void Transform::SetScale(glm::vec3 scalar)
{
	m_scale = scalar;
	m_localTransformChangedFlag = true;
}

void Transform::FlagChildren()
{
	std::vector<std::shared_ptr<Entity>> children;

	for (auto child : children)
		child->GetComponent<Transform>()->SetWorldTransformFlag(true);
}

void Transform::RebuildLocalTransformMatrix()
{
	glm::mat4 translationMatrix = glm::translate(glm::mat4(1.0f), m_position);
	glm::mat4 pitchMatrix = glm::rotate(glm::mat4(1.0f), glm::radians(m_rotation.x), k_XNormal);
	glm::mat4 yawMatrix = glm::rotate(glm::mat4(1.0f), glm::radians(m_rotation.y), k_YNormal);
	glm::mat4 rollMatrix = glm::rotate(glm::mat4(1.0f), glm::radians(m_rotation.z), k_ZNormal);
	glm::mat4 scaleMatrix = glm::scale(glm::mat4(1.0f), m_scale);

	glm::mat4 rotationMatrix = rollMatrix * yawMatrix * pitchMatrix;
	m_localTransformMatrix = translationMatrix * rotationMatrix * scaleMatrix;
	// FIXME: commenting this out for now. not sure how the entity parent system is meant to work. for now worldTransformMatrix will just be a copy of local transform (so it will be correct for root objects at least)
	//worldTransformMatrix = entity->getParent()->GetTransform()->GetWorldTransformMatrix() * localTransformMatrix;
	//m_worldTransformMatrix = m_localTransformMatrix; //temporary

}

void Transform::RebuildWorldTransformMatrix()
{
	auto h = GetEntity()->GetComponent<Hierarchy>();
	if (!h)
	{
		m_worldTransformMatrix = m_localTransformMatrix;
		return;
	}
	std::shared_ptr<Entity> parent = h->GetParent();

	if ((parent != nullptr) && (m_inheritsParentTransform == true))
	{
		m_worldTransformMatrix = parent->GetComponent<Transform>()->GetWorldTransformMatrix() * m_localTransformMatrix;
	}
	else
	{
		m_worldTransformMatrix = m_localTransformMatrix;
	}
}

void Hierarchy::Start()
{
	//Do not call a components constructor, use this instead.
}

void Hierarchy::SetParent(std::shared_ptr<Entity> parent)
{
	if (GetParent())
	{
		GetParent()->GetComponent<Hierarchy>()->RemoveChild(GetEntity());
	}
	else
	{
		GetScene()->m_rootEntities.erase(std::remove(GetScene()->m_rootEntities.begin(), GetScene()->m_rootEntities.end(), GetEntity()), GetScene()->m_rootEntities.end());
	}

	if (GetParent())
	{
		m_parent = parent;
		GetParent()->GetComponent<Hierarchy>()->AddChild(GetEntity());
	}
	else
	{
		m_parent.reset();
		GetScene()->m_rootEntities.push_back(GetEntity());
	}
	

	
	
}

void Hierarchy::AddChild(std::shared_ptr<Entity> child)
{
	m_children.push_back(child);
}

void Hierarchy::RemoveChild(std::shared_ptr<Entity> child)
{
	auto it = m_children.begin();
	while (it != m_children.end())
	{
		++it;
		if (*it == child)
			break;
	}
	if (it != m_children.end())
		m_children.erase(it);
}

void Entity::Draw(GPUHandle commandBuffer, uint32_t frameIndex)
{
	for (auto& child : GetComponent<Hierarchy>()->GetChildren())
	{
		child->Draw(commandBuffer, frameIndex);
	}
	for (auto& comp : m_components)
	{
		if (comp->IsEnabled())
			comp->Draw(commandBuffer, frameIndex);
	}
	
	ObjectUniforms* uniforms = reinterpret_cast<ObjectUniforms*>(m_uniforms->GetBuffer());
	auto transform_comp = GetComponent<Transform>();
	uniforms->m_modelToWorld = transform_comp->GetWorldTransformMatrix();
	m_uniforms->Bind(commandBuffer, frameIndex);
	RenderServer::GetGizmo().BindAndDraw(commandBuffer, frameIndex);
}

void Entity::Init()
{
	AddComponent<Transform>();
	AddComponent<Hierarchy>();
	m_uniforms = std::make_shared<UniformBuffer>(1, RenderServer::GetObjectDescriptorSetLayout(), sizeof(ObjectUniforms));
}

void Entity::Update(float deltatime)
{
	for (auto& comp : m_components)
	{
		if (comp->IsEnabled())
			comp->Update(deltatime);
	}
}
#include "entity.h"
#include "scene.h"
#include "engine.h"

using namespace PEngine;

const glm::vec3 Transform::k_XNormal = glm::vec3(1.0f, 0.0f, 0.0f);
const glm::vec3 Transform::k_ZNormal = glm::vec3(0.0f, 0.0f, 1.0f);
const glm::vec3 Transform::k_YNormal = glm::vec3(0.0f, 1.0f, 0.0f);

void Transform::Update(float deltatime) 
{
	if (m_localTransformChangedFlag)
	{
		RebuildLocalTransformMatrix();
		RebuildWorldTransformMatrix();
		m_localTransformChangedFlag = false;
	}
	if (m_worldTransformChangedFlag)
	{
		RebuildWorldTransformMatrix();
		m_worldTransformChangedFlag = false;
	}
}

glm::vec3 PEngine::Transform::GetPosition()
{
	float worldX = m_worldTransformMatrix[0][3];
	float worldY = m_worldTransformMatrix[1][3];
	float worldZ = m_worldTransformMatrix[2][3];
	return glm::vec3(worldX, worldY, worldZ);
}

glm::vec3 PEngine::Transform::GetScale()
{
	float scalePerAxis[3];
	glm::vec3 axisScale;
	for (int axisIterator = 0; axisIterator < 3; axisIterator++)
	{
		axisScale = glm::vec3(m_worldTransformMatrix[0][axisIterator], m_worldTransformMatrix[1][axisIterator], m_worldTransformMatrix[2][axisIterator]);
		scalePerAxis[axisIterator] = glm::length(axisScale);
	}
	return glm::vec3(scalePerAxis[0], scalePerAxis[1], scalePerAxis[2]);
}

void Transform::Translate(glm::vec3 translator)
{
	m_position += translator;
	FlagThisAndChildren();
}

void Transform::SetPosition(glm::vec3 translator) //broken
{
	FlagThisAndChildren();
	auto h = GetEntity()->GetComponent<Hierarchy>();
	if (!h)
	{
		m_position = translator;
		return;
	}
	std::shared_ptr<Entity> parent = h->GetParent();
	if ((parent != nullptr) && (m_inheritsParentTransform == true))
	{
		m_position = translator;
	}
	
	float worldX = m_worldTransformMatrix[0][3];
	float worldY = m_worldTransformMatrix[1][3];
	float worldZ = m_worldTransformMatrix[2][3];
	glm::vec3 worldVec = glm::vec3(worldX, worldY, worldZ);
	m_position += translator - worldVec;
	
}

void Transform::SetLocalPosition(glm::vec3 translator)
{
	m_position = translator;
	FlagThisAndChildren();
	m_localTransformChangedFlag = true;
}

void Transform::Rotate(glm::dvec3 rotator)
{
	m_rotation += rotator;
	FlagThisAndChildren();
	m_localTransformChangedFlag = true;
}

void Transform::SetOrientation(glm::dvec3 rotator)
{
	m_rotation = rotator;
	FlagThisAndChildren();
	m_localTransformChangedFlag = true;
}

void Transform::ChangeScale(glm::vec3 scalar)
{
	m_scale += scalar;
	FlagThisAndChildren();
	m_localTransformChangedFlag = true;
}

void PEngine::Transform::SetScale(glm::vec3 scalar)
{
}

void Transform::SetLocalScale(glm::vec3 scalar)
{
	m_scale = scalar;
	FlagThisAndChildren();
	m_localTransformChangedFlag = true;
}

void Transform::FlagThisAndChildren()
{
	m_worldTransformChangedFlag = true;
	auto hierarchy = GetEntity()->GetComponent<Hierarchy>();
	if (hierarchy)
	{
		std::vector<std::shared_ptr<Entity>> children = hierarchy->GetChildren();


		for (auto child : children)
			child->GetComponent<Transform>()->FlagThisAndChildren();
	}
	

}

void Transform::RebuildLocalTransformMatrix()
{
	//glm::mat4 translationMatrix = glm::translate(glm::mat4(1.0), m_position);
	//glm::mat4 pitchMatrix = glm::rotate(glm::mat4(1.0f), glm::radians(m_rotation.x), k_XNormal);
	//glm::mat4 yawMatrix = glm::rotate(glm::mat4(1.0f), glm::radians(m_rotation.y), k_YNormal);
	//glm::mat4 rollMatrix = glm::rotate(glm::mat4(1.0f), glm::radians(m_rotation.z), k_ZNormal);

	m_localTransformMatrix = glm::translate(glm::mat4(1.0f), m_position) * glm::mat4_cast(m_orientation) * glm::scale(glm::mat4(1.0f), m_scale);

	/*glm::mat4 scaleMatrix = glm::scale(glm::mat4(1.0f), m_scale);

	glm::mat4 rotationMatrix = rollMatrix * yawMatrix * pitchMatrix;
	m_localTransformMatrix = translationMatrix * rotationMatrix * scaleMatrix;*/
}

void Transform::RebuildWorldTransformMatrix()
{
	auto hierarchy = GetEntity()->GetComponent<Hierarchy>();
	if (!hierarchy)
	{
		m_worldTransformMatrix = m_localTransformMatrix;
		return;
	}
	std::shared_ptr<Entity> parent = hierarchy->GetParent();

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

	if (parent)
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
	
	if (Engine::GetShowDebugAxes())
	{
		ObjectUniforms* uniforms = reinterpret_cast<ObjectUniforms*>(m_uniforms->GetBuffer());
		auto transform_comp = GetComponent<Transform>();
		uniforms->m_modelToWorld = transform_comp->GetWorldTransformMatrix();
		m_uniforms->Bind(commandBuffer, frameIndex);
		RenderServer::GetGizmo().BindAndDraw(commandBuffer, frameIndex);
	}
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

	auto h = GetComponent<Hierarchy>();
	if (!h)
		return;

	for (auto& child : h->GetChildren())
	{
		child->Update(deltatime);
	}
}
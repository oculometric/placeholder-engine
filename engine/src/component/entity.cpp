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

	std::shared_ptr<Hierarchy> hierarchy = GetEntity()->GetComponent<Hierarchy>();
	if (hierarchy)
	{
		std::shared_ptr<Entity> parent = hierarchy->GetParent();
		if (parent)
		{
			std::shared_ptr<Transform> parentTransform = parent->GetComponent<Transform>();
			return parentTransform->GetPosition() + parentTransform->GetOrientation() * (parentTransform->GetScale() * m_position);
		}
	}
	return m_position;
}

glm::quat PEngine::Transform::GetOrientation()
{
	std::shared_ptr<Hierarchy> hierarchy = GetEntity()->GetComponent<Hierarchy>();
	if (hierarchy)
	{
		std::shared_ptr<Entity> parent = hierarchy->GetParent();
		if (parent)
		{
			return parent->GetComponent<Transform>()->GetOrientation() * m_orientation;
		}
	}
	return m_orientation;
}

glm::vec3 PEngine::Transform::GetScale()
{
	std::shared_ptr<Hierarchy> hierarchy = GetEntity()->GetComponent<Hierarchy>();
	if (hierarchy)
	{
		std::shared_ptr<Entity> parent = hierarchy->GetParent();
		if (parent)
		{
			return parent->GetComponent<Transform>()->GetScale() * m_scale;
		}
	}
	return m_orientation;
}

void Transform::Translate(glm::vec3 translator)
{
	std::shared_ptr<Hierarchy> hierarchy = GetEntity()->GetComponent<Hierarchy>();
	if (hierarchy)
	{
		std::shared_ptr<Entity> parent = hierarchy->GetParent();
		if (parent)
		{
			std::shared_ptr<Transform> parentTransform = parent->GetComponent<Transform>();
			glm::quat parentOrientation = parentTransform->GetOrientation();
			glm::vec3 parentScale = parentTransform->GetScale();

			glm::vec3 localDelta = glm::inverse(parentOrientation) * (translator / parentScale);
			m_position += localDelta;
			FlagThisAndChildren();
			m_localTransformChangedFlag = true;
			return;
		}
	}
	m_position += translator;
	FlagThisAndChildren();
	m_localTransformChangedFlag = true;
}

void PEngine::Transform::TranslateLocal(glm::vec3 translator)
{
	m_position += translator;
	FlagThisAndChildren();
	m_localTransformChangedFlag = true;
}

void Transform::SetPosition(glm::vec3 translator) //still broken, return to this
{
	
	/*auto h = GetEntity()->GetComponent<Hierarchy>();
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
	m_position += translator - worldVec;*/
	std::shared_ptr<Hierarchy> hierarchy = GetEntity()->GetComponent<Hierarchy>();
	if (hierarchy)
	{
		std::shared_ptr<Entity> parent = hierarchy->GetParent();
		if (parent)
		{
			std::shared_ptr<Transform> parentTransform = parent->GetComponent<Transform>();
			
			glm::vec3 parentPosition = parentTransform->GetPosition();
			glm::vec3 parentScale = parentTransform->GetScale();
			glm::quat parentOrientation = parentTransform->GetOrientation();

			glm::vec3 localPosition = glm::inverse(parentOrientation) * (translator - parentPosiiton);
			localPosition /= parentScale;

			m_position = localPosition;

			FlagThisAndChildren();
			m_localTransformChangedFlag = true;
			return;
		}
	}

	m_position = translator;

	FlagThisAndChildren();
	m_localTransformChangedFlag = true;
}

void Transform::SetLocalPosition(glm::vec3 translator)
{
	m_position = translator;
	FlagThisAndChildren();
	m_localTransformChangedFlag = true;
}

void Transform::Rotate(glm::vec3 rotator)
{
	glm::quat rotatorQuat = glm::quat(glm::radians(rotator));
	m_orientation *= rotatorQuat;
	std::shared_ptr<Hierarchy> hierarchy = GetEntity()->GetComponent<Hierarchy>();
	if (hierarchy)
	{
		std::shared_ptr<Entity> parent = hierarchy->GetParent();
		if (parent)
		{
			std::shared_ptr<Transform> parentTransform = parent->GetComponent<Transform>();
			glm::quat parentOrientation = parentTransform->GetOrientation();
			
			m_orientation = glm::inverse(parentOrientation) * rotatorQuat * parentOrientation * m_orientation;
			m_orientation = glm::normalize(m_orientation);

			FlagThisAndChildren();
			m_localTransformChangedFlag = true;
			return;
			
		}
	}
	m_orientation = rotatorQuat * m_orientation;
	m_orientation = glm::normalize(m_orientation);
	FlagThisAndChildren();
	m_localTransformChangedFlag = true;
}

void PEngine::Transform::RotateLocal(glm::vec3 rotator)
{
	glm::quat rotatorQuat = glm::quat(glm::radians(rotator));
	m_orientation *= rotatorQuat;
	m_orientation = glm::normalize(m_orientation);
	FlagThisAndChildren();
	m_localTransformChangedFlag = true;
}

void Transform::SetOrientation(glm::dvec3 rotator)
{
	glm::quat rotatorQuat = glm::quat(glm::radians(rotator));
	m_orientation *= rotatorQuat;
	std::shared_ptr<Hierarchy> hierarchy = GetEntity()->GetComponent<Hierarchy>();
	if (hierarchy)
	{
		std::shared_ptr<Entity> parent = hierarchy->GetParent();
		if (parent)
		{
			std::shared_ptr<Transform> parentTransform = parent->GetComponent<Transform>();
			glm::quat parentOrientation = parentTransform->GetOrientation();

			m_orientation = glm::inverse(parentOrientation) * rotatorQuat;
			m_orientation = glm::normalize(m_orientation);

			FlagThisAndChildren();
			m_localTransformChangedFlag = true;
			return;

		}
	}
	m_orientation = glm::normalize(rotatorQuat);
	FlagThisAndChildren();
	m_localTransformChangedFlag = true;
}

void PEngine::Transform::SetLocalOrientation(glm::dvec3 rotator)
{
	m_orientation = glm::quat(glm::radians(rotator));
	m_orientation = glm::normalize(m_orientation);
	FlagThisAndChildren();
	m_localTransformChangedFlag = true;
}

void Transform::Scale(glm::vec3 scalar)
{
	m_scale += scalar;
	FlagThisAndChildren();
	m_localTransformChangedFlag = true;
}

void PEngine::Transform::SetScale(glm::vec3 scalar)
{
	std::shared_ptr<Hierarchy> hierarchy = GetEntity()->GetComponent<Hierarchy>();
	if (hierarchy)
	{
		std::shared_ptr<Entity> parent = hierarchy->GetParent();
		if (parent)
		{
			std::shared_ptr<Transform> parentTransform = parent->GetComponent<Transform>();
			glm::vec3 parentScale = parentTransform->GetScale();

			m_scale = scalar / parentScale;

			FlagThisAndChildren();
			m_localTransformChangedFlag = true;
			return;

		}
	}
	FlagThisAndChildren();
	m_localTransformChangedFlag = true;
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
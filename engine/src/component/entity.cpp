#include "entity.h"
#include "scene.h"
#include "engine.h"

using namespace PEngine;

const glm::vec3 Transform::k_XNormal = glm::vec3(1.0f, 0.0f, 0.0f);
const glm::vec3 Transform::k_ZNormal = glm::vec3(0.0f, 0.0f, 1.0f);
const glm::vec3 Transform::k_YNormal = glm::vec3(0.0f, 1.0f, 0.0f);

void Transform::Update(float deltatime) 
{
	/*if (m_localTransformChangedFlag)
	{
		RebuildLocalTransformMatrix();
		RebuildWorldTransformMatrix();
		m_localTransformChangedFlag = false;
	}
	if (m_worldTransformChangedFlag)
	{
		RebuildWorldTransformMatrix();
		m_worldTransformChangedFlag = false;
	}*/

	RebuildLocalTransformMatrix();
	RebuildWorldTransformMatrix();
}

glm::vec3 Transform::GetWorldPosition()
{

	/*auto hierarchy = GetEntity()->GetComponent<Hierarchy>();
	if (hierarchy)
	{
		auto parent = hierarchy->GetParent();
		if (parent)
		{
			auto parentTransform = parent->GetComponent<Transform>();
			return parentTransform->GetPosition() + parentTransform->GetOrientation() * (parentTransform->GetScale() * m_position);
		}
	}*/
	CheckDirty();
	glm::vec3 position;
	glm::quat orientation;
	glm::vec3 scale;
	glm::vec3 skew;
	glm::vec4 perspective;
	glm::decompose(m_worldTransformMatrix, scale, orientation, position, skew, perspective);
	return position;
}

glm::vec3 Transform::GetLocalPosition()
{
	CheckDirty();
	return m_position;
}



glm::quat Transform::GetWorldOrientationQuat()
{
	/*auto hierarchy = GetEntity()->GetComponent<Hierarchy>();
	if (hierarchy)
	{
		auto parent = hierarchy->GetParent();
		if (parent)
		{
			return parent->GetComponent<Transform>()->GetOrientation() * m_orientation;
		}
	}*/
	CheckDirty();
	glm::vec3 position;
	glm::quat orientation;
	glm::vec3 scale;
	glm::vec3 skew;
	glm::vec4 perspective;
	glm::decompose(m_worldTransformMatrix, scale, orientation, position, skew, perspective);
	return orientation;
}


glm::highp_vec3 Transform::GetWorldOrientationEuler()
{
	/*auto hierarchy = GetEntity()->GetComponent<Hierarchy>();
	if (hierarchy)
	{
		auto parent = hierarchy->GetParent();
		if (parent)
		{
			return parent->GetComponent<Transform>()->GetOrientation() * m_orientation;
		}
	}*/
	CheckDirty();
	glm::vec3 position;
	glm::quat orientation;
	glm::vec3 scale;
	glm::vec3 skew;
	glm::vec4 perspective;
	glm::decompose(m_worldTransformMatrix, scale, orientation, position, skew, perspective);
	return glm::eulerAngles(orientation);
}

glm::quat Transform::GetLocalOrientationQuat()
{
	CheckDirty();
	return m_orientation;
}

glm::highp_vec3 Transform::GetLocalOrientationEuler()
{
	CheckDirty();
	return glm::eulerAngles(m_orientation);
}

glm::vec3 Transform::GetWorldScale()
{
	/*auto hierarchy = GetEntity()->GetComponent<Hierarchy>();
	if (hierarchy)
	{
		std::shared_ptr<Entity> parent = hierarchy->GetParent();
		if (parent)
		{
			return parent->GetComponent<Transform>()->GetScale() * m_scale;
		}
	}*/
	CheckDirty();
	glm::vec3 position;
	glm::quat orientation;
	glm::vec3 scale;
	glm::vec3 skew;
	glm::vec4 perspective;
	glm::decompose(m_worldTransformMatrix, scale, orientation, position, skew, perspective);
	return scale;
}

glm::vec3 Transform::GetLocalScale()
{ 
	CheckDirty();
	return m_scale; 
}

glm::mat4 Transform::GetLocalTransformMatrix() 
{ 
	CheckDirty();
	return m_localTransformMatrix; 
}

glm::mat4 Transform::GetWorldTransformMatrix() 
{ 
	CheckDirty();
	return m_worldTransformMatrix; 
}


//void TranslateWorld(glm::vec3 translator);
void Transform::TranslateLocal(glm::vec3 translator)
{ 
	m_position += translator; 
	LocalDirty();
}
//void SetWorldPosition(glm::vec3 translator);
void Transform::SetLocalPosition(glm::vec3 newPosition)
{ 
	m_position = newPosition; 
	LocalDirty();
}

//void RotateWorld(glm::vec3 rotationAxis, float rotationValueRadians);
void Transform::RotateLocal(glm::vec3 rotator)
{ 
	m_orientation = glm::quat(glm::radians(rotator)) * m_orientation; 
	LocalDirty();
}
//void SetWorldOrientation(glm::vec3 newRotation);
void Transform::SetLocalOrientationEuler(glm::vec3 newOrientation)
{ 
	m_orientation = glm::quat(glm::radians(newOrientation)); 
	LocalDirty();
}

void Transform::SetLocalOrientationQuat(glm::quat newOrientation)
{
	m_orientation = newOrientation;
	LocalDirty();
}

void Transform::ScaleLocal(glm::vec3 scalar)
{ 
	m_scale *= scalar; 
	LocalDirty();
}
//void SetWorldScale(glm::vec3 scalar);
void Transform::SetLocalScale(glm::vec3 newScale)
{ 
	m_scale = newScale; 
	LocalDirty();
}

//void Transform::TranslateWorld(glm::vec3 translator)
//{
//	/*auto hierarchy = GetEntity()->GetComponent<Hierarchy>();
//	if (hierarchy)
//	{
//		std::shared_ptr<Entity> parent = hierarchy->GetParent();
//		if (parent)
//		{
//			auto parentTransform = parent->GetComponent<Transform>();
//			glm::quat parentOrientation = parentTransform->GetOrientation();
//			glm::vec3 parentScale = parentTransform->GetScale();
//
//			glm::vec3 localDelta = glm::inverse(parentOrientation) * (translator / parentScale);
//			m_position += localDelta;
//			FlagThisAndChildren();
//			m_localTransformChangedFlag = true;
//			return;
//		}
//	}
//	m_position += translator;
//	FlagThisAndChildren();
//	m_localTransformChangedFlag = true;*/
//	m_worldTransformMatrix = glm::translate(m_worldTransformMatrix, translator);
//}

//void PEngine::Transform::Translate(glm::vec3 translator)
//{
//	/*m_position += translator;
//	FlagThisAndChildren();
//	m_localTransformChangedFlag = true;*/
//	m_localTransformMatrix = glm::translate(m_localTransformMatrix, translator);
//}

//void Transform::SetWorldPosition(glm::vec3 translator)
//{
//	/*auto hierarchy = GetEntity()->GetComponent<Hierarchy>();
//	if (hierarchy)
//	{
//		std::shared_ptr<Entity> parent = hierarchy->GetParent();
//		if (parent)
//		{
//			auto parentTransform = parent->GetComponent<Transform>();
//
//			glm::vec3 parentPosition = parentTransform->GetPosition();
//			glm::vec3 parentScale = parentTransform->GetScale();
//			glm::quat parentOrientation = parentTransform->GetOrientation();
//
//			glm::vec3 localPosition = glm::inverse(parentOrientation) * (translator - parentPosition);
//			localPosition /= parentScale;
//
//			m_position = localPosition;
//
//			FlagThisAndChildren();
//			m_localTransformChangedFlag = true;
//			return;
//		}
//	}
//
//	m_position = translator;
//
//	FlagThisAndChildren();
//	m_localTransformChangedFlag = true;*/
//	DecomposeWorld();
//
//	m_worldTransformMatrix = glm::translate(m_worldTransformMatrix, translator - m_position);		
//}

//void Transform::SetPosition(glm::vec3 translator)
//{
//	/*m_position = translator;
//	FlagThisAndChildren();
//	m_localTransformChangedFlag = true;*/
//	DecomposeLocal();
//	m_localTransformMatrix = glm::translate(m_localTransformMatrix, translator - m_position);
//}

//void Transform::RotateWorld(glm::vec3 rotationAxis, float rotationValueDegrees)
//{
//	/*glm::quat rotatorQuat = glm::quat(glm::radians(rotator));
//	m_orientation *= rotatorQuat;
//	auto hierarchy = GetEntity()->GetComponent<Hierarchy>();
//	if (hierarchy)
//	{
//		std::shared_ptr<Entity> parent = hierarchy->GetParent();
//		if (parent)
//		{
//			auto parentTransform = parent->GetComponent<Transform>();
//			glm::quat parentOrientation = parentTransform->GetOrientation();
//			
//			m_orientation = glm::inverse(parentOrientation) * rotatorQuat * parentOrientation * m_orientation;
//			m_orientation = glm::normalize(m_orientation);
//
//			FlagThisAndChildren();
//			m_localTransformChangedFlag = true;
//			return;
//			
//		}
//	}
//	m_orientation = rotatorQuat * m_orientation;
//	m_orientation = glm::normalize(m_orientation);
//	FlagThisAndChildren();
//	m_localTransformChangedFlag = true;*/
//	m_worldTransformMatrix = glm::rotate(m_worldTransformMatrix, glm::radians(rotationValueDegrees), rotationAxis);
//}

//void PEngine::Transform::Rotate(glm::vec3 rotationAxis, float rotationValueDegrees)
//{
//	/*glm::quat rotatorQuat = glm::quat(glm::radians(rotator));
//	m_orientation *= rotatorQuat;
//	m_orientation = glm::normalize(m_orientation);
//	FlagThisAndChildren();
//	m_localTransformChangedFlag = true;*/
//
//	m_localTransformMatrix = glm::rotate(m_localTransformMatrix, glm::radians(rotationValueDegrees), rotationAxis);
//}

//void Transform::SetWorldOrientation(glm::vec3 newRotation)
//{
//	/*glm::quat rotatorQuat = glm::quat(glm::radians(rotator));
//	m_orientation *= rotatorQuat;
//	auto hierarchy = GetEntity()->GetComponent<Hierarchy>();
//	if (hierarchy)
//	{
//		std::shared_ptr<Entity> parent = hierarchy->GetParent();
//		if (parent)
//		{
//			auto parentTransform = parent->GetComponent<Transform>();
//			glm::quat parentOrientation = parentTransform->GetOrientation();
//
//			m_orientation = glm::inverse(parentOrientation) * rotatorQuat;
//			m_orientation = glm::normalize(m_orientation);
//
//			FlagThisAndChildren();
//			m_localTransformChangedFlag = true;
//			return;
//
//		}
//	}
//	m_orientation = glm::normalize(rotatorQuat);
//	FlagThisAndChildren();
//	m_localTransformChangedFlag = true;*/
//
//	DecomposeWorld();
//	glm::vec3 eulerRotation = glm::radians(glm::eulerAngles(m_orientation));
//	m_worldTransformMatrix = glm::rotate(m_worldTransformMatrix, glm::radians(rotationValueDegrees) - (eulerRotation * rotationAxis), rotationAxis); //subtracting 
//
//}

//void PEngine::Transform::SetOrientation(glm::vec3 rotationAxis, float rotationValueDegrees)
//{
//	m_orientation = glm::quat(glm::radians(rotator));
//	m_orientation = glm::normalize(m_orientation);
//	FlagThisAndChildren();
//	m_localTransformChangedFlag = true;
//}

//void Transform::Scale(glm::vec3 scalar)
//{
//	m_scale += scalar;
//	FlagThisAndChildren();
//	m_localTransformChangedFlag = true;
//}

//void PEngine::Transform::SetWorldScale(glm::vec3 scalar)
//{
//	auto hierarchy = GetEntity()->GetComponent<Hierarchy>();
//	if (hierarchy)
//	{
//		std::shared_ptr<Entity> parent = hierarchy->GetParent();
//		if (parent)
//		{
//			auto parentTransform = parent->GetComponent<Transform>();
//			glm::vec3 parentScale = parentTransform->GetScale();
//
//			m_scale = scalar / parentScale;
//
//			FlagThisAndChildren();
//			m_localTransformChangedFlag = true;
//			return;
//
//		}
//	}
//	FlagThisAndChildren();
//	m_localTransformChangedFlag = true;
//}

//void Transform::SetScale(glm::vec3 scalar)
//{
//	m_scale = scalar;
//	FlagThisAndChildren();
//	m_localTransformChangedFlag = true;
//}

//void Transform::FlagThisAndChildren()
//{
//	m_worldTransformChangedFlag = true;
//	auto hierarchy = GetEntity()->GetComponent<Hierarchy>();
//	if (hierarchy)
//	{
//		std::vector<std::shared_ptr<Entity>> children = hierarchy->GetChildren();
//
//
//		for (auto child : children)
//			child->GetComponent<Transform>()->FlagThisAndChildren();
//	}
//	
//
//}

void Transform::RebuildLocalTransformMatrix()
{
	//glm::mat4 translationMatrix = glm::translate(glm::mat4(1.0), m_position);
	//glm::mat4 pitchMatrix = glm::rotate(glm::mat4(1.0f), glm::radians(m_rotation.x), k_XNormal);
	//glm::mat4 yawMatrix = glm::rotate(glm::mat4(1.0f), glm::radians(m_rotation.y), k_YNormal);
	//glm::mat4 rollMatrix = glm::rotate(glm::mat4(1.0f), glm::radians(m_rotation.z), k_ZNormal);
	m_localDirty = false;
	m_localTransformMatrix = glm::translate(glm::mat4(1.0f), m_position) * glm::mat4_cast(m_orientation) * glm::scale(glm::mat4(1.0f), m_scale);

	/*glm::mat4 scaleMatrix = glm::scale(glm::mat4(1.0f), m_scale);

	glm::mat4 rotationMatrix = rollMatrix * yawMatrix * pitchMatrix;
	m_localTransformMatrix = translationMatrix * rotationMatrix * scaleMatrix;*/
}

void Transform::RebuildWorldTransformMatrix()
{
	m_worldDirty = false;
	auto hierarchy = GetEntity()->GetComponent<Hierarchy>();
	if (!hierarchy)
	{
		m_worldTransformMatrix = m_localTransformMatrix;
		return;
	}
	std::shared_ptr<Entity> parent = hierarchy->GetParent();

	if ((parent != nullptr) /*&& (m_inheritsParentTransform == true)*/)
	{
		m_worldTransformMatrix = parent->GetComponent<Transform>()->GetWorldTransformMatrix() * m_localTransformMatrix;
	}
	else
	{
		m_worldTransformMatrix = m_localTransformMatrix;
	}
}

void Transform::CheckDirty()
{
	if (m_localDirty)
	{
		RebuildLocalTransformMatrix();
	}
	if (m_worldDirty)
	{
		RebuildWorldTransformMatrix();
	}
}

void Transform::LocalDirty()
{
	m_localDirty = true;
	WorldDirty();
}

void Transform::WorldDirty()
{
	m_worldDirty = true;
	auto hierarchy = GetEntity()->GetComponent<Hierarchy>();
	if (hierarchy)
	{
		auto children = hierarchy->GetChildren();
		for (auto child : children)
		{
			child->GetComponent<Transform>()->WorldDirty();
		}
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
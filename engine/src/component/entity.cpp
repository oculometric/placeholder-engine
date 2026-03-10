#include "entity.h"
#include "scene.h"

namespace PEngine
{
	Entity::Entity()
	{
		AddComponent<Transform>();
		AddComponent<Hierarchy>();
	}

	//Entity::Entity(std::shared_ptr<Entity> parent)
	//{
	//	AddComponent<Transform>();
	//	AddComponent<Hierarchy>();
	//	GetComponent<Hierarchy>()->SetParent(parent);
	//}

	Entity::~Entity()
	{

	}




	const glm::vec3 Transform::k_XNormal = glm::vec3(1.0f, 0.0f, 0.0f);
	const glm::vec3 Transform::k_ZNormal = glm::vec3(0.0f, 1.0f, 0.0f);
	const glm::vec3 Transform::k_YNormal = glm::vec3(0.0f, 0.0f, 1.0f);

	void Transform::Update() 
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

	void PEngine::Transform::SetPosition(glm::vec3 translator)
	{
		m_position = translator;
		m_localTransformChangedFlag = true;
	}

	void PEngine::Transform::Rotate(glm::vec3 rotator)
	{
		m_rotation += rotator;
		m_localTransformChangedFlag = true;
	}

	void PEngine::Transform::SetOrientation(glm::vec3 rotator)
	{
		m_rotation = rotator;
		m_localTransformChangedFlag = true;
	}

	void PEngine::Transform::ChangeScale(glm::vec3 scalar)
	{
		m_scale += scalar;
		m_localTransformChangedFlag = true;
	}

	void PEngine::Transform::SetScale(glm::vec3 scalar)
	{
		m_scale = scalar;
		m_localTransformChangedFlag = true;
	}

	void Transform::FlagChildren()
	{
		std::vector<std::shared_ptr<Entity>> children; //entity GetComponent<Hierarchy>()->GetChildren();
		

		for (auto child : children)
		{
			child->GetComponent<Transform>()->SetWorldTransformFlag(true);
		}
	}

	void Transform::RebuildLocalTransformMatrix()
	{
		glm::mat4 translationMatrix = glm::translate(glm::mat4(1.0f), m_position);
		glm::mat4 pitchMatrix = glm::rotate(glm::mat4(1.0f), glm::radians(m_rotation.x), k_ZNormal);
		glm::mat4 yawMatrix = glm::rotate(glm::mat4(1.0f), glm::radians(m_rotation.y), k_YNormal);
		glm::mat4 rollMatrix = glm::rotate(glm::mat4(1.0f), glm::radians(m_rotation.z), k_XNormal);
		glm::mat4 scaleMatrix = glm::scale(glm::mat4(1.0f), m_scale);

		glm::mat4 rotationMatrix = rollMatrix * yawMatrix * pitchMatrix;
		m_localTransformMatrix = translationMatrix * rotationMatrix * scaleMatrix;
		// FIXME: commenting this out for now. not sure how the entity parent system is meant to work. for now worldTransformMatrix will just be a copy of local transform (so it will be correct for root objects at least)
		//worldTransformMatrix = entity->getParent()->GetTransform()->GetWorldTransformMatrix() * localTransformMatrix;
		//m_worldTransformMatrix = m_localTransformMatrix; //temporary

	}

	void PEngine::Transform::RebuildWorldTransformMatrix()
	{
		auto h = GetOwner()->GetComponent<Hierarchy>();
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





	Hierarchy::Hierarchy(std::shared_ptr<Entity> parent)
	{
		m_parent = parent;
	}

	void Hierarchy::SetParent(std::shared_ptr<Entity> parent)
	{
		m_parent = parent;
	}
}

#pragma once

#include <common.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/matrix_inverse.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/matrix_decompose.hpp>
#include <component.h>
#include <vector>
#include <graphics.h>

namespace PEngine
{

class Transform : public Component
{
private:
	/*bool m_localTransformChangedFlag = true;
	bool m_worldTransformChangedFlag = true;*/
	/*bool m_inheritsParentTransform = true;*/

	
	glm::vec3 m_position = { 0, 0, 0 };
	glm::quat m_orientation = glm::identity<glm::quat>();
	glm::vec3 m_scale = { 1, 1, 1 };

	glm::mat4 m_localTransformMatrix = glm::mat4(1);
	glm::mat4 m_worldTransformMatrix = glm::mat4(1);

public:
	glm::vec3 GetPosition();
	glm::vec3 GetLocalPosition() { return m_position; }

	glm::quat GetOrientation();
	glm::quat GetOrientationAsVec3();
	glm::quat GetLocalOrientation() { return m_orientation; }
	glm::quat GetLocalOrientationAsVec3() { return glm::eulerAngles(m_orientation)}

	glm::vec3 GetScale();
	glm::vec3 GetLocalScale() { return m_scale; }

	glm::mat4 GetLocalTransformMatrix() { return m_localTransformMatrix; }
	glm::mat4 GetWorldTransformMatrix() { return m_worldTransformMatrix; }

	//void TranslateWorld(glm::vec3 translator);
	void Translate(glm::vec3 translator) { m_position += translator; }
	//void SetWorldPosition(glm::vec3 translator);
	void SetPosition(glm::vec3 newPosition) { m_position = newPosition; }

	//void RotateWorld(glm::vec3 rotationAxis, float rotationValueRadians);
	void Rotate(glm::vec3 rotator) { m_orientation = glm::quat(glm::radians(newRotation)) * m_orientation; }
	//void SetWorldOrientation(glm::vec3 newRotation);
	void SetOrientation(glm::vec3 newOrientation) { m_orientation = glm::quat(glm::radians(newOrientation)); }

	void Scale(glm::vec3 scalar) { m_scale *= scalar; }
	//void SetWorldScale(glm::vec3 scalar);
	void SetScale(glm::vec3 newScale) { m_scale = newScale; }

	/*void FlagThisAndChildren();*/
	/*void SetWorldTransformFlag(bool flag) { m_worldTransformChangedFlag = flag; }*/
	/*void SetInheritsParentTransform(bool inheritsParentTransform) { m_inheritsParentTransform = inheritsParentTransform; }*/

	//void Start() override;
	void Update(float deltatime) override;

private:
	void RebuildLocalTransformMatrix();
	void RebuildWorldTransformMatrix();

	static const glm::vec3 k_XNormal;
	static const glm::vec3 k_ZNormal;
	static const glm::vec3 k_YNormal;
};

class Scene;

class Hierarchy : public Component
{
private:
	std::weak_ptr<Entity> m_parent;
	std::vector<std::shared_ptr<Entity>> m_children;
	std::weak_ptr<Scene> m_scene;

	void AddChild(std::shared_ptr<Entity> child);
	

public:
	void Start() override;
	void SetParent(std::shared_ptr<Entity> parent);
	void SetScene(std::shared_ptr<Scene> scene) { m_scene = scene; }
	void RemoveChild(std::shared_ptr<Entity> child);

	std::shared_ptr<Entity> GetParent() { return m_parent.lock(); }
	std::vector<std::shared_ptr<Entity>> GetChildren() { return m_children; }
	std::shared_ptr<Scene> GetScene() { return m_scene.lock(); }
};

class Entity : public std::enable_shared_from_this<Entity>
{
	friend class Scene;
private:
	std::shared_ptr<UniformBuffer> m_uniforms;
	std::vector<std::shared_ptr<Component>> m_components;
	std::string m_name;

public:
	/*Creates a new component of the given type and assigns this entity as it's owner
	and add it to its components list
	*/
	template<typename T>
	std::shared_ptr<T> AddComponent()
	{
		std::shared_ptr<T> component = std::make_shared<T>();
		component->AssignEntity(shared_from_this());
		m_components.push_back(component);
		component->Start();

		return component;
	}

	template <typename T>
	T* GetComponent()
	{
		for (auto& comp : m_components)
		{
			T* cast = dynamic_cast<T*>(comp.get());
			if (cast)							   //Might change this later to use an ID system.
				return cast;
		}
		return nullptr;//if no component found return nullptr
	}

	template <typename T>
	void RemoveComponent()
	{
		for (auto& comp : m_components)
		{
			T* cast = dynamic_cast<T*>(comp.get());
			if (cast)
			{
				m_components.erase(std::remove(m_components.begin(), m_components.end(), comp), m_components.end());
			}
		}
	}

	void SetEntityName(const std::string& name)
	{
		m_name = name;
	}

	std::string GetEntityName()
	{
		return m_name;
	}

	void Delete() { }

	void Draw(GPUHandle commandBuffer, uint32_t frameIndex);

	std::vector<std::shared_ptr<Component>>& GetAllComponents() { return m_components; }

private:
	void Init();

	void Update(float deltatime);
};

}
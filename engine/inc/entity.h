#pragma once

#include <common.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/matrix_inverse.hpp>
#include <glm/gtc/quaternion.hpp>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/matrix_decompose.hpp>
#include <component.h>
#include <vector>
#include <graphics.h>

namespace PEngine
{
	// Entity component handling position, rotation, and scale of objects in the scene
class Transform : public Component
{
private:
	bool m_localDirty = true; //has local transform data changed since last matrix rebuild
	bool m_worldDirty = true; //has a parent's transform data changed since last matrix rebuild

	
	glm::vec3 m_position = { 0, 0, 0 }; //position in local space
	glm::quat m_orientation = glm::identity<glm::quat>(); //orientation in local space
	glm::vec3 m_scale = { 1, 1, 1 }; //scale in local space

	glm::mat4 m_localTransformMatrix = glm::mat4(1);
	glm::mat4 m_worldTransformMatrix = glm::mat4(1);

public:
	/**
	* @brief Returns the position of the entity this transform belongs to in world space.
	* 
	* @returns a vec3 representing the x, y, and z position of the entity in world space.
	*/
	glm::vec3 GetWorldPosition();
	/**
	* @brief Returns the position of the entity this transform belongs to in local space.
	*
	* @returns a vec3 representing the x, y, and z position of the entity in local space.
	*/
	glm::vec3 GetLocalPosition();
	/**
	* @brief Returns the orientation of the entity this transform belongs to in world space as a quaternion.
	*
	* @returns a quaternion representing the w, x, y, and z orientation of the entity in world space.
	*/
	glm::quat GetWorldOrientationQuat();
	/**
	* @brief Returns the orientation of the entity this transform belongs to in world space as a vec3.
	*
	* @returns a vec3 representing the x, y, and z orientation of the entity in world space.
	*/
	glm::highp_vec3 GetWorldOrientationEuler();
	/**
	* @brief Returns the orientation of the entity this transform belongs to in local space as a quaternion.
	*
	* @returns a quaternion representing the w, x, y, and z orientation of the entity in local space.
	*/
	glm::quat GetLocalOrientationQuat();
	/**
	* @brief Returns the orientation of the entity this transform belongs to in local space as a vec3.
	*
	* @returns a vec3 representing the x, y, and z orientation of the entity in local space.
	*/
	glm::highp_vec3 GetLocalOrientationEuler();


	/**
	* @brief Returns the scale of the entity this transform belongs to in world space as a vec3.
	*
	* @returns a vec3 representing the x, y, and z scale of the entity in world space.
	*/
	glm::vec3 GetWorldScale();
	/**
	* @brief Returns the scale of the entity this transform belongs to in local space as a vec3.
	*
	* @returns a vec3 representing the x, y, and z scale of the entity in local space.
	*/
	glm::vec3 GetLocalScale();

	/**
	* @brief Returns the matrix of the entity this transform belongs to in local space as a mat4.
	*
	* @returns a mat4 representing the complete transform data of the entity in local space.
	*/
	glm::mat4 GetLocalTransformMatrix();
	/**
	* @brief Returns the matrix of the entity this transform belongs to in world space as a mat4.
	*
	* @returns a mat4 representing the complete transform data of the entity in world space.
	*/
	glm::mat4 GetWorldTransformMatrix();

	/**
	* @brief Changes the position of the entity this transform belongs to in local space.
	*
	* @param the vec3 values added to the existing transform local position.
	*/
	void TranslateLocal(glm::vec3 translator);
	/**
	* @brief Sets the position of the entity this transform belongs to in local space.
	*
	* @param the vec3 values the local position will be set to.
	*/
	void SetLocalPosition(glm::vec3 newPosition);

	/**
	* @brief Changes the orientation of the entity this transform belongs to in local space.
	*
	* @param the vec3 values added as euler angles to the existing transform local position. Converted to quaternions internally.
	*/
	void RotateLocal(glm::vec3 rotator);
	/**
	* @brief Sets the orientation of the entity this transform belongs to in local space.
	*
	* @param the vec3 values the local rotation will be set to. Converted to quaternions internally.
	*/
	void SetLocalOrientationEuler(glm::vec3 newOrientation);
	/**
	* @brief Sets the orientation of the entity this transform belongs to in local space.
	*
	* @param the quaternion the local rotation will be set to.
	*/
	void SetLocalOrientationQuat(glm::quat newOrientation);

	/**
	* @brief multiplies the scale of the entity this transform belongs to in local space.
	*
	* @param the vec3 values the local scale will be multiplied by.
	*/
	void ScaleLocal(glm::vec3 scalar);
	/**
	* @brief sets the scale of the entity this transform belongs to in local space.
	*
	* @param the vec3 values the local scale will be set to.
	*/
	void SetLocalScale(glm::vec3 newScale);
	/**
	* @brief calls the transform's matrix rebuild functions.
	*/
	void Update(float deltatime) override;
protected:
	/**
	* @brief sets the world dirty flag of this transform and the transform of this entities' children to true.
	*/
	void WorldDirty();
private:
	/**
	* @brief checks both dirty flags, rebuilding the corresponding matrix if flag is true.
	*/
	void CheckDirty();
	/**
	* @brief sets the local dirty flag of this transform and calls WorldDirty().
	*/
	void LocalDirty();
	
	/**
	* @brief Rebuilds the local transform matrix using m_position, m_orientation, and m_scale.
	*/
	void RebuildLocalTransformMatrix();
	/**
	* @brief Rebuilds the world transform matrix by multiplying the local transform matrix by its parents world transform matrix if it has a parent. Also calls recursively upwards to ensure parents' world matrices are accurate.
	*/
	void RebuildWorldTransformMatrix();

	static const glm::vec3 k_XNormal; //a constant direction defining the X axis.
	static const glm::vec3 k_ZNormal; //a constant direction defining the Z axis.
	static const glm::vec3 k_YNormal; //a constant direction defining the Y axis.
};

class Scene;

class Hierarchy : public Component
{
private:
	std::weak_ptr<Entity> m_parent; //the entity's parent. nullptr if entity has no parent.
	std::vector<std::shared_ptr<Entity>> m_children; //the entity's children. nullptr if entity has no children.
	std::weak_ptr<Scene> m_scene; //the scene the entity belongs in.

	/**
	* @brief Adds an entity to this entity's m_children vector list.
	* 
	* @param The child entity to be added.
	*/
	void AddChild(std::shared_ptr<Entity> child); 
	

public:
	void Start() override;
	/**
	* @brief Sets the parent of entity this function is called from to the entity being passed. Also handles adding and removing itself from new and old parent entities.
	*
	* @param The new parent entity.
	*/
	void SetParent(std::shared_ptr<Entity> parent);
	/**
	* @brief Sets the scene the entity is part of.
	*
	* @param The scene.
	*/
	void SetScene(std::shared_ptr<Scene> scene) { m_scene = scene; }
	/**
	* @brief Removes the entity from the vector of children on the entity this function was called from, if it is currently included. Should not be manually called as SetParent already handles this.
	*
	* @param The child to be removed.
	*/
	void RemoveChild(std::shared_ptr<Entity> child);

	/**
	* @brief Returns the parent entity of this entity.
	*
	* @returns a shared pointer reference to the parent entity.
	*/
	std::shared_ptr<Entity> GetParent() { return m_parent.lock(); }
	/**
	* @brief Returns all child entities of this entity.
	*
	* @returns a vector of shared pointer references to the all child entities.
	*/
	std::vector<std::shared_ptr<Entity>> GetChildren() { return m_children; }
	/**
	* @brief Returns the scene this entity is part of.
	* 
	* @returns a shared pointer reference to the scene this entity is part of.
	*/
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
	/*
	* @brief Returns the entered component, as long as the entity has this component
	*/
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

	/*
	* @brief removed the entered component from the entity
	*/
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
	/*
	* @brief Set the entities name
	*/
	void SetEntityName(const std::string& name)
	{
		m_name = name;
	}
	/*
	* @brief returns the entities names
	*/
	std::string GetEntityName()
	{
		return m_name;
	}

	/*
	* @brief Draws the entities onto the screen
	*/
	void Draw(GPUHandle commandBuffer, uint32_t frameIndex);

	/*
	* @brief returns all components on this entity.
	*/
	std::vector<std::shared_ptr<Component>>& GetAllComponents() { return m_components; }

private:
	void Init();

	void Update(float deltatime);
};

}
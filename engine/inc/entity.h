#pragma once

#include <common.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/matrix_inverse.hpp>
#include <component.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/matrix_inverse.hpp>
#include <vector>
#include <memory>


namespace PEngine
{
	class Entity
	{

	public:
		static std::shared_ptr<Entity> create()
		{
			auto shared = std::make_shared<Entity>();

			shared->self_ref = shared;

			return shared;
		}

		Entity();
		~Entity();

		/*Creates a new component of the given type and assigns this entity as it's owner
		and add it to its components list
		*/
		template<typename T>
		std::shared_ptr<T> AddComponent()
		{
			std::shared_ptr<T> component = std::make_shared<T>();
			component->entity = self_ref;
			components.push_back(component);
			return component;
		}
	
		template <typename T>
		std::shared_ptr<T> GetComponent()
		{
			for (auto& comp : components)
			{
				auto cast = std::dynamic_pointer_cast<T>(comp);
				if (cast)							   //Might change this later to use an ID system.
					return cast;
			}
			return nullptr;//if no component found return nullptr
		}

		//Start, Awake and Update for all components on this entity
		void Awake()
		{
			for (auto& comp : components)
			{
				if (comp->IsEnabled())
				comp->Awake();
			}
		}
		//Not sure how we are going to use Start and or Awake functions, so these are placeholder.
		void Start()
		{
			for (auto& comp : components)
			{
				if (comp->IsEnabled())
				comp->Start();
			}
		}
	
		void Update()
		{
			for (auto& comp : components)
			{
				if (comp->IsEnabled())
				comp->Update();
			}
		}
	
		//Entity(std::shared_ptr<Entity> parent);
	private:
		std::vector<std::shared_ptr<Component>> components;
		std::shared_ptr<Entity> self_ref = self_ref;
	};

	class Transform : public Component
	{
	public:
		glm::vec3 GetPosition() { return m_position; }
		glm::vec3 GetRotation() { return m_rotation; }
		glm::vec3 GetScale() { return m_scale; }
		glm::mat4 GetLocalTransformMatrix() { return m_localTransformMatrix; }
		glm::mat4 GetWorldTransformMatrix() { return m_worldTransformMatrix; }

		

		void Translate(glm::vec3 translator);
		void SetPosition(glm::vec3 translator);
		void Rotate(glm::vec3 rotator);
		void SetOrientation(glm::vec3 rotator);
		void ChangeScale(glm::vec3 scalar);
		void SetScale(glm::vec3 scalar);

		void FlagChildren();
		void SetWorldTransformFlag(bool flag) { m_worldTransformChangedFlag = flag; }
		void SetInheritsParentTransform(bool inheritsParentTransform) { m_inheritsParentTransform = inheritsParentTransform; }

		//void Start() override;
		void Update() override;

	private:
		bool m_localTransformChangedFlag = true;
		bool m_worldTransformChangedFlag = true;
		bool m_inheritsParentTransform = true;

		glm::vec3 m_position = { 0, 0, 0 };
		glm::vec3 m_rotation = { 0, 0, 0 }; //replace with quaternion
		glm::vec3 m_scale = { 1, 1, 1 };

		glm::mat4 m_localTransformMatrix = glm::mat4(1);
		glm::mat4 m_worldTransformMatrix = glm::mat4(1);

		void RebuildLocalTransformMatrix();
		void RebuildWorldTransformMatrix();

		static const glm::vec3 k_XNormal;
		static const glm::vec3 k_ZNormal;
		static const glm::vec3 k_YNormal;
	};


	class Hierarchy : public Component
	{
	public:
		Hierarchy() = default;
		Hierarchy(std::shared_ptr<Entity> parent);
		void SetParent(std::shared_ptr<Entity> parent);

		std::shared_ptr<Entity> GetParent() { return m_parent; }
		std::vector<std::shared_ptr<Entity>> GetChildren() { return m_children; }
	private:
		std::shared_ptr<Entity> m_parent;
		std::vector<std::shared_ptr<Entity>> m_children;


	};
}
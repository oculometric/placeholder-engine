#pragma once

#include <common.h>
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

		Entity();

		~Entity();

		/*Creates a new component of the given type and assigns this entity as it's owner
		and add it to its components list
		*/
		template<typename T>
		std::shared_ptr<T> AddComponent()
		{
			std::shared_ptr<T> component = std::make_shared<T>();
			component->entity = this;
			components.push_back(component);
			return component;
		}
	
		template <typename T>
		T* GetComponent()
		{
			for (auto& comp : components)
			{
				T* cast = dynamic_cast<T*>(comp.get());//if cast matches a component in the list return it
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
	
	private:
		std::vector<std::shared_ptr<Component>> components;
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

	private:
		bool m_localTransformChangedFlag = true;
		bool m_worldTransformChangedFlag = true;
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
		Hierarchy(Entity* parent);
		void ChangeParent(Entity* parent);

		Entity* GetParent() { return m_parent; }
		std::vector<Entity*> GetChildren() { return m_children; }
	private:
		Entity* m_parent;
		std::vector<Entity*> m_children;


	};
}
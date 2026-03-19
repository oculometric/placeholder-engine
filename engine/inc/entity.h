#pragma once

#include <common.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/matrix_inverse.hpp>
#include <component.h>
#include <vector>
#include <memory>
#include <stdexcept>


namespace PEngine
{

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
		void Update(float deltatime) override;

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

		void Start() override;
		void SetParent(Entity* parent);
		void AddChild(Entity* child);
		void RemoveChild(Entity* child);

		Entity* GetParent() { return m_parent; }
		std::vector<Entity*> GetChildren() { return m_children; }

	private:
		Entity* m_parent = nullptr;
		std::vector<Entity*> m_children;


	};

	class Entity
	{
		friend class Scene;
	public:
		/*Creates a new component of the given type and assigns this entity as it's owner
		and add it to its components list
		*/
		template<typename T>
		std::shared_ptr<T> AddComponent()
		{
			if (std::is_base_of_v<Component, T>)
			{
				std::shared_ptr<T> component = std::make_shared<T>();
				component->AssignEntity(this);
				components.push_back(component);

				component->Start();

				return component;
			}
			
			throw std::invalid_argument("Invalid class type added, ensure this class inherits from Component.");
		}

		template <typename T>
		T* GetComponent()
		{
			for (auto& comp : components)
			{
				T* cast = dynamic_cast<T*>(comp.get());
				if (cast)							   //Might change this later to use an ID system.
					return cast;
			}
			
			//throw std::invalid_argument("No component found. Entity missing component type"); 
			return nullptr;//if no component found return nullptr
		}

			void Delete()
		{
			//TODO:
		}


	private:
		void Init()
		{
			AddComponent<Transform>();
			AddComponent<Hierarchy>();
		}

		void Update(float deltatime)
		{
			for (auto& comp : components)
			{
				if (comp->IsEnabled())
				comp->Update(deltatime);
			}
		}


		std::vector<std::shared_ptr<Component>> components;
	};

}
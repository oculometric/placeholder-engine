#pragma once

#include <common.h>
#include <component.h>
#include <vector>
#include <memory>

namespace PEngine
{
	class Entity
	{
	public:
		// FIXME: entity should ALWAYS have a Transform component!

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

	
		//Start and Update for all components on this entity
		void Start()
		{
			for (auto& comp : components)
			{
				comp->Start();
			}
		}
	
		void Update()
		{
			for (auto& comp : components)
			{
				comp->Update();
			}
		}
	
	private:
		std::vector<std::shared_ptr<Component>> components;
	};
}
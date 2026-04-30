#pragma once

#include <common.h>

namespace PEngine
{

class Entity;

class Component
{
public:
	std::shared_ptr<Entity> GetEntity() 
	{
		return m_entity.lock();
	}

	void AssignEntity(std::shared_ptr<Entity> e)
	{
		m_entity = e;
	}

	virtual void Start(){}
	virtual void Update(float deltatime){}
	virtual void FixedDeltaTime(float deltatime){}

	virtual void Draw(GPUHandle commandBuffer, uint32_t frameIndex){};

	bool IsEnabled()
	{
		return m_enabled;
	}

	void Enable()
	{
		m_enabled = true;
	}

	void Disable()
	{
		m_enabled = false;
	}

	virtual ~Component() = default;
private:
	bool m_enabled = true;
	std::weak_ptr<Entity> m_entity;
};

/*How to Use:
*Create an entity for example Entity player
*Then Player.AddComponent<Transform>();
*This will probably change with Lukes additions so this is placeholder for now
* TODO: Update this file with scene graph changes and update scengraph to work with this
* */

};
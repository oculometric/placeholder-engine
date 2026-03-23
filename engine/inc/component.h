#pragma once

#include <memory>
#include <common.h>

namespace PEngine
{

class Entity;

class Component
{
private:
public:

	Entity* GetEntity() const
	{
		return entity;
	}

	void AssignEntity(Entity* e)
	{
		entity = e;
	}

	void RemoveComponent()
	{
		//TODO:
	}

	virtual void Start(){}
	virtual void Update(float deltatime){}
	virtual void FixedDeltaTime(float deltatime){}

	virtual void Draw(GPUHandle commandBuffer, uint32_t frameIndex){};

	bool IsEnabled()
	{
		return enabled;
	}

	void Enable()
	{
		enabled = true;
	}

	void Disable()
	{
		enabled = false;
	}


	virtual ~Component() = default;
private:
	bool enabled = true;
	Entity* entity = nullptr;
};

/*How to Use:
*Create an entity for example Entity player
*Then Player.AddComponent<Transform>();
*This will probably change with Lukes additions so this is placeholder for now
* TODO: Update this file with scene graph changes and update scengraph to work with this
* */

};
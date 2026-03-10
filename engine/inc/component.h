#pragma once
#include <memory>

namespace PEngine
{

class Entity;

class Component
{
private:
public:
	std::weak_ptr<Entity> entity;
	std::shared_ptr<Entity> GetOwner() const
	{
		return entity.lock();
	}
		
	virtual void Awake(){}
	virtual void Start(){}
	virtual void Update(){}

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

private:
	bool enabled = true;
};
	
/*How to Use:
*Create an entity for example Entity player
*Then Player.AddComponent<Transform>();
*This will probably change with Lukes additions so this is placeholder for now
* TODO: Update this file with scene graph changes and update scengraph to work with this
* */

};
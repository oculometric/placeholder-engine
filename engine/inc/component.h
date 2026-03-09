#pragma once

namespace PEngine
{

class Entity;

class Component
{
public:
		
	virtual void Awake(){}
	virtual void Start(){}//DO not use: only here for legacy code
	virtual void Update(){}

	Entity* GetEntity()
	{
		return entity;
	}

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

	Entity* entity = nullptr;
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
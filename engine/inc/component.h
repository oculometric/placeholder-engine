#pragma once

namespace PEngine
{
	class Entity;

	class Component
	{
	public:
		Entity* entity = nullptr;
		
		virtual void Start(){}
		virtual void Update(){}
	};

	//Example component class
	class Transform : public Component
	{
	public:

		void Start() override
		{
			
		}
	
		void Update() override
		{

		}

		void EXAMPLE()
		{
			//would be done somewhere else, just an example on how to use.
			Entity player;

			player.AddComponent<Transform>();
			player.GetComponent<Transform>();
		}
	};
	/*How to Use:
	*Create an entity for example Entity player
	*Then Player.AddComponent<Transform>();
	*This will probably change with Lukes additions so this is placeholder for now
	* TODO: Update this file with scene graph changes and update scengraph to work with this
	* */
};
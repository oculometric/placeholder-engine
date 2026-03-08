#include "entity.h"
#include "scene.h"

namespace PEngine
{
	Entity::Entity()
	{
		AddComponent<Transform>();
	}

	Entity::~Entity()
	{

	}
}

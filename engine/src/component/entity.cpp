#include "entity.h"
#include "scene.h"

namespace PEngine
{
	Entity::Entity()
	{
		this->AddComponent<Transform>();
	}

	Entity::~Entity()
	{

	}
}

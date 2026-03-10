#pragma once

#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/matrix_inverse.hpp>
#include <component.h>
#include <entity.h>
#include <common.h>

namespace PEngine
{

class Scene
{
public:
	std::vector<Entity*> m_rootEntities;

	void Update();
	void Draw(GPUHandle commandBuffer, uint32_t frameIndex) const;



	Entity* AddEntity()
	{
		Entity* entity = new Entity();

		m_rootEntities.push_back(entity);

		return entity;
	}

private:

};


}
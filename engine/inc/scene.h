#pragma once

#include <vector>
#include <component.h>
#include <entity.h>
#include <common.h>

namespace PEngine
{

class Scene
{
public:
	std::vector<std::shared_ptr<Entity>> m_rootEntities;

	void Update(float deltaTime);
	void Draw(GPUHandle commandBuffer, uint32_t frameIndex) const;
};

}
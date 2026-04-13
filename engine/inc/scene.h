#pragma once

#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/matrix_inverse.hpp>
#include <component.h>
#include <entity.h>
#include <common.h>
#include "packetmanager.h"

namespace PEngine
{

class Scene
{
public:
	~Scene();

	std::vector<Entity*> m_rootEntities;

	void Update(float deltatime);
	void Draw(GPUHandle commandBuffer, uint32_t frameIndex) const;



	Entity* AddEntity();
	Entity* AddEntity(Entity* parent);

	Transform* GetSceneCameraTransform() const;

private:

};


}
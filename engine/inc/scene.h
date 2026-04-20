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

class Scene : public std::enable_shared_from_this<Scene>
{
public:
	Scene() = default;
	~Scene();

	std::vector<std::shared_ptr<Entity>> m_rootEntities;

	void Update(float deltatime);
	void Draw(GPUHandle commandBuffer, uint32_t frameIndex) const;
	void ChildDraw(std::shared_ptr<Entity> parent, GPUHandle commandBuffer, uint32_t frameIndex) const;

	std::shared_ptr<Entity> AddEntity();
	std::shared_ptr<Entity> AddEntity(std::shared_ptr<Entity> parent);

	Transform* GetSceneCameraTransform() const;

private:

};


}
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

class Texture;
class Material;

class Scene : public std::enable_shared_from_this<Scene>
{
private:
	std::shared_ptr<Material> m_skyboxMaterial;

public:
	Scene() = default;
	~Scene();

	std::vector<std::shared_ptr<Entity>> m_rootEntities;
	std::vector<std::shared_ptr<Entity>> m_allEntities;
	std::shared_ptr<Texture> m_skyboxTexture;

	void Update(float deltatime);
	void Draw(GPUHandle commandBuffer, uint32_t frameIndex);

	std::shared_ptr<Entity> AddEntity();
	std::shared_ptr<Entity> AddEntity(std::shared_ptr<Entity> parent);
	std::shared_ptr<Entity> FindEntity(std::string name);

	void DeleteEntity(std::shared_ptr<Entity> entity);

	Transform* GetSceneCameraTransform() const;
};

}
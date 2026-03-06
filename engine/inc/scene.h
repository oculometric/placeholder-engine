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
	std::vector<std::shared_ptr<Entity>> rootEntities;

	void Update(float deltaTime);
	void Draw(GPUHandle commandBuffer, uint32_t frameIndex) const;
};

class Transform : public Component
{
public:
	glm::vec3 GetPosition() { return position; }
	glm::vec3 GetRotation() { return rotation; }
	glm::vec3 GetScale() { return scale; }
	glm::mat4 GetLocalTransformMatrix() { return localTransformMatrix; }
	glm::mat4 GetWorldTransformMatrix() { return worldTransformMatrix; }

	void Translate(glm::vec3 translator);
	void SetPosition(glm::vec3 translator);
	void Rotate(glm::vec3 rotator);
	void SetOrientation(glm::vec3 rotator);
	void ChangeScale(glm::vec3 scalar);
	void SetScale(glm::vec3 scalar);

private:
	bool hasChangedFlag = true; //may be unneccesary
	glm::vec3 position = { 0, 0, 0 };
	glm::vec3 rotation = { 0, 0, 0 }; //replace with quaternion
	glm::vec3 scale = { 1, 1, 1 };

	glm::mat4 localTransformMatrix = glm::mat4(1);
	glm::mat4 worldTransformMatrix = glm::mat4(1);

	void RebuildLocalTransformMatrix();

	static const glm::vec3 kXNormal;
	static const glm::vec3 kZNormal;
	static const glm::vec3 kYNormal;
};


class Hierarchy : public Component
{
public:
	Hierarchy(Entity* parent);
	void ChangeParent(Entity* parent);

	Entity* GetParent() { return parent; }
	std::vector<Entity*> GetChildren() { return children; }
private:
	Entity* parent;
	std::vector<Entity*> children;


};

}
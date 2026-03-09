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
	std::vector<std::shared_ptr<Entity>> m_rootEntities;

	void Update();
	void Draw(GPUHandle commandBuffer, uint32_t frameIndex) const;
};

//class Transform : public Component
//{
//public:
//	glm::vec3 GetPosition() { return m_position; }
//	glm::vec3 GetRotation() { return m_rotation; }
//	glm::vec3 GetScale() { return m_scale; }
//	glm::mat4 GetLocalTransformMatrix() { return m_localTransformMatrix; }
//	glm::mat4 GetWorldTransformMatrix() { return m_worldTransformMatrix; }
//
//	void Translate(glm::vec3 translator);
//	void SetPosition(glm::vec3 translator);
//	void Rotate(glm::vec3 rotator);
//	void SetOrientation(glm::vec3 rotator);
//	void ChangeScale(glm::vec3 scalar);
//	void SetScale(glm::vec3 scalar);
//
//private:
//	bool m_localTransformChangedFlag = true; 
//	bool m_worldTransformChangedFlag = true; 
//	glm::vec3 m_position = { 0, 0, 0 };
//	glm::vec3 m_rotation = { 0, 0, 0 }; //replace with quaternion
//	glm::vec3 m_scale = { 1, 1, 1 };
//
//	glm::mat4 m_localTransformMatrix = glm::mat4(1);
//	glm::mat4 m_worldTransformMatrix = glm::mat4(1);
//
//	void RebuildLocalTransformMatrix();
//	void RebuildWorldTransformMatrix();
//
//	static const glm::vec3 k_XNormal;
//	static const glm::vec3 k_ZNormal;
//	static const glm::vec3 k_YNormal;
//};
//
//
//class Hierarchy : public Component
//{
//public:
//	Hierarchy(Entity* parent);
//	void ChangeParent(Entity* parent);
//
//	Entity* GetParent() { return m_parent; }
//	std::vector<Entity*> GetChildren() { return m_children; }
//private:
//	Entity* m_parent;
//	std::vector<Entity*> m_children;
//
//
//};

}
#pragma once
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/matrix_inverse.hpp>

namespace PEngine
{

	class SceneNode
	{
	public:
		SceneNode(SceneNode* parent);
		SceneNode* getParent() { return parent; }
		std::vector<SceneNode*> getAllChildren() { return children; }
		Transform* GetTransform() { return transform; }
	private:
		SceneNode* parent;
		std::vector<SceneNode*> children;
		Transform* transform;
		//std::vector<Component> components;
	};


	class Transform
	{

	public:
		Transform(SceneNode* owner);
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

		static void test();

	private:
		bool hasChangedFlag = true; //may be unneccesary
		SceneNode* owner;
		glm::vec3 position;
		glm::vec3 rotation; //replace with quaternion
		glm::vec3 scale;

		glm::mat4 localTransformMatrix;
		glm::mat4 worldTransformMatrix;

		void RebuildLocalTransformMatrix();

		static const glm::vec3 kXNormal;
		static const glm::vec3 kZNormal;
		static const glm::vec3 kYNormal;

	
	

	};

}
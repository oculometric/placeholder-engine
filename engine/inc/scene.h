#pragma once
#include <vector>
#include <glm/glm.hpp>

namespace PEngine
{

	class SceneNode
	{
	public:
		SceneNode* getParent() { return parent; }
		std::vector<SceneNode*> getAllChildren() { return children; }
		Transform getWorldTransform() { return local_transform; }
	private:
		SceneNode* parent;
		std::vector<SceneNode*> children;
		Transform local_transform;
		//std::vector<Component> components;
	};


	class Transform
	{

	public:
		glm::vec3 getPosition() { return position; }
		glm::vec3 getRotation() { return rotation; }
		glm::vec3 getScale() { return scale; }

		void translate(glm::vec3 translator);
		void setPosition(glm::vec3 translator);

	private:
		glm::vec3 position;
		glm::vec3 rotation; //replace with quaternion
		glm::vec3 scale;

	
	

	};

}
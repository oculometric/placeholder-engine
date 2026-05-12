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
	class Engine;

class Scene : public std::enable_shared_from_this<Scene>
{
	friend class Engine;
private:
	std::shared_ptr<Material> m_skyboxMaterial;

public:
	Scene() = default;
	~Scene();

	std::vector<std::shared_ptr<Entity>> m_rootEntities; //A vector list of all entities in the scene which have no parent
	std::vector<std::shared_ptr<Entity>> m_allEntities; //A vector list of all entities in the scene
	std::shared_ptr<Texture> m_skyboxTexture; //The skybox texture

	/**
	* @brief Iterates through each entity in the scene, calling their update.
	*
	* @param the time passed in seconds since last update.
	*/
	void Update(float deltatime);
	/**
	 * @brief Issues draw commands needed to render the scene. Should
	 * only be called during as part of a `RenderServer::RecordRenderCommands`
	 * call stack.
	 *
	 * @param commandBuffer When using Vulkan, handle for a GPU command
	 * buffer object into which draw commands will be emitted.
	 * @param frameIndex Index of the frame being drawn; used for certain
	 * in-flight GPU resources such as descriptor sets.
	 */
	void Draw(GPUHandle commandBuffer, uint32_t frameIndex);

	/**
	* @brief Adds an entity with no parent to this scene, adding it to m_rootEntities
	*/
	std::shared_ptr<Entity> AddEntity();
	/**
	* @brief Adds an entity with a parent to this scene.
	*
	* @param the parent assigned to the new entity.
	*/
	std::shared_ptr<Entity> AddEntity(std::shared_ptr<Entity> parent);
	

	/**
	* @brief Deletes the passed entity, removing it from the scene as well as from both m_rootEntities and m_allEntities.
	*
	* @param the entity being deleted.
	*/
	void DeleteEntity(std::shared_ptr<Entity> entity);

	/**
	* @brief Gets the transform of the scene's camera.
	*
	* @returns a pointer to the scene camera's transform.
	*/
	Transform* GetSceneCameraTransform() const;

	/**
	* @brief Gets the current scene.
	*
	* @returns a shared pointer to the current scene.
	*/
	static std::shared_ptr<Scene> GetCurrentScene();

	/**
	* @brief Changes the current scene.
	*
	* @param The new scene.
	*/
	static void SetCurrentScene(const std::shared_ptr<Scene>& scene);
	/**
	* @brief Performs a depth-first search through the scene graph, checking for entities with a name matching that passed into this function.
	*
	* @returns a shared pointer to the first entity found with a name matching the passed parameter.
	* 
	* @param the name of the desired entity being searched for.
	*/
	static std::shared_ptr<Entity> GetEntityInCurrentScene(const std::string& objectName);
	/**
	* @brief Performs a depth-first search through the passed entity's children, checking for entities with a name matching that passed into this function.
	*
	* @returns a shared pointer to the first entity found with a name matching the passed parameter.
	*
	* @param the name of the desired entity being searched for.
	*/
	static std::weak_ptr<Entity> GetEntityInChildren(const std::string& objectName, Hierarchy* parent);

	/*
	 * @brief Loads a scene from a JSON file. The JSON file should be formatted according to the one defined in TestingScene.json.
	 * @param json_path The file path to the JSON file to load the scene from.
	 * @returns A shared pointer to the loaded scene, or nullptr if the file could not be loaded or parsed.
	 * @ author Ryan Moakes
	 */
	static std::shared_ptr<Scene> LoadSceneFromJson(const std::string& json_path);

};

}
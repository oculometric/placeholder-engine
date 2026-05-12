# namespace: PEngine; class(es): [Scene]

## Overview

| Copyable | Movable | Component |

The Scene class contains all objects included in a loaded level or screen, containing a vector of root entities which can be added to. Scene is responsible for calling the update function of all objects contained within it.

## Types

| Types                       | Meaning                                                       |
|-----------------------------|---------------------------------------------------------------|
| Scene             | Contains all objects included in a given level or screen, as well as functionality for updating, drawing and adding them.                                            |

## Functions

| public Scene Functions          | Job                                               |
|-----------------------------------------|---------------------------------------------------|
| void Update (float deltaTime)          | Iterates through all objects in the Scene, calling their Update functions. |
| void Draw (GPUHandle commandBuffer, uint32_t frameIndex)           | Iterates through all objects in the scene, rendering them to the screen. Should not be called outside the RenderServer::RecordRenderCommands call stack.               |
| std::shared_ptr&lt;Entity&gt; AddEntity ()                 | Creates a new Entity and adds it to the Scene's root entity vector.                |
| std::shared_ptr&lt;Entity&gt; AddEntity (std::shared_ptr&lt;Entity&gt; parent)                 | Creates a new Entity and adds it to the parent Entity's children vector. Also supports adding Entity to Scene's root Entity vector if the passed argument is nullptr.                |
| std::shared_ptr&lt;Entity&gt; DeleteEntity (std::shared_ptr&lt;Entity&gt; entity)                 | Removes all references to the passed entity from the scene and its entities, and deletes the entity.                |
| Transform* GetSceneCameraTransform() const                 | Returns a pointer to the transform data of the scene's camera.                |
| std::shared_ptr&lt;Scene&gt; GetCurrentScene() const                 | Returns a pointer to the current scene.                |
| static void SetCurrentScene(const std::shared_ptr&lt;Scene&gt; scene) const                 | Changes the current scene.                |
| static std::shared_ptr&lt;Entity&gt; GetEntityInCurrentScene(const std::string& objectName)                 | Performs a depth-first search through the scene graph, returning the first entity found whose name matches that passed into the function.                |
| static std::weak_ptr&lt;Entity&gt; GetEntityInChildren(const std::string& objectName, Hierarchy* parent)                 | Performs a depth-first search through the passed parent's children, returning the first entity found whose name matches that passed into the function.                |
| static std::shared_ptr&lt;Scene&gt; LoadSceneFromJson(const std::string& json_path)                 | Loads a scene from a JSON file formatted according to the one defined in TestingScene.json, returning a pointer to the loaded scene. Function Authored by Ryan Moakes.               |



## Revisions/Updates

| Revision								  | Description % Rationale				              |
|-----------------------------------------|---------------------------------------------------|
| [16/03/26] Added - AddEntity functionality expanded           | AddEntity now has an overload to support adding entities to the root entity vector without requiring nullptr to be passed.        			  |
| [19/03/26] Added - DeleteEntity          | Entities can now be deleted from the scene, with all references to them in entity lists being removed.       			  |


## Critical Reflection

The scene class was created on the first day of the project, however it was left mostly unfinished due to a lack of understanding of what functions would be necessary inside the scene class. This is a result of lacklustre research into similar engines and their scenes and what functionality they contain. To address this in future projects, research should be done ahead of time to better understand the scope of parts of engines and, more generally, projects. The requirements of each class should also be defined pro-actively, by asking the team where possible. 



## Relevant Sources

>Section Owner: [Luke Coulson], [c019950l@student.staffs.ac.uk] | First Created: [23/03/2026] Last Updated: [23/03/2026].
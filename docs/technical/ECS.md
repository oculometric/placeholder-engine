
# namespace: [PEngine]; classes: [Entity] [Component]

## Overview
The ECS consits of two different classes that are the Component class and the Entity class, The entity class is created on a scene and exists in there, whereas a component is create on an entity and can only exist in an entity. Both these classes function together to create usable entities in a scene that can perform given tasks depending on the components function that is on the entity.

This system is reponsable for adding and getting components on entities. Components can only be created on entities and should be done as such. Components store data
and handle their logic, such as running their own updates. Components and entities when being implemented should not use their constructors and instead use their "Awake()" functions. 

Entities are created with both Transform and Hierarchy components, meaning these do not need to be added. Entities also only exist in a given scene and should
not be made outside of a scene. For example Scene->AddEntity. It is more clear how this is used in the usage examples section.

<br>

## Types<br>
All types should be in PEngine.

| types                       | meaning                                                                                                                                                           |
|-----------------------------|-------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| Class Entity                  | Stores all information and functions relevent for entities, such as adding components                                                                    |
| Class Component | Virtual class to be inherited by components

# Component:

## Functions<br>

| public component class definitions   | what it does                               
|-----------------------------------------------|---------------------------------------------|
| void Awake()   | First thing called and acts as the components constructor, should be used to assign variables or call functions.
| void Update()  | Updates this code every frame.
| void Enable()   | Enables the component.
| void Disable() | Disables the component.
| void Enabled() | Returns false if the component is disabled or returns true if the component is enabled.|



<br>

## Variables<br>

| private component class definitions   | what it does                                | Default Value |
|-----------------------------------------------|---------------------------------------------|---------------|
| Entity entity                       | Stores the entity that the component is attached to.         | nullptr             |
| Bool enabled      | Tracks if the component is enabled or disabled | true |

<br>

# Entity:

## Functions:

 public component class definitions   | what it does                               
|-----------------------------------------------|---------------------------------------------|
| void Awake()   | First thing called and acts as the entites constructor, should be used to assign variables or call functions.
| void Start()   | Legacy, same function as Awake().
| void Update()  | Updates this code every frame.
| Template<typename T> std::shared_ptr<T> AddComponent   | Add a component to the component, as long as it inherits the component class.
| Template<typename T> T* GetComponent   | Returns the given component if the component it on the entity.


## Variables<br>

| private entity class definitions | what is does | Default Value |
|-----------------------------------------------|---------------------------------------------|---------------|
| std::vector<std::shared_ptr<Component>> components | Stores all components on this entity | empty


<br>

## Usage examples: <br>

## Creating a component <br>
```
Transform.h

Class Transfom : public Component
{
public:

    void Awake() override;
    void Update() override; 
    //Add as needed.

Private:
    //Add as needed.
}

Transform.cpp

Transform::Awake()
{
    //Code
}

Transform::Update()
{
    //Code
}
```
<br>

## Creating an entity and adding a component <br>
```
main.cpp

int main()
{
    auto scene = std::make_shared<Scene>();

    entity = scene->AddEntity();

    entity->AddComponent<Transform>();

    entity->Start();
}

```

## Reflective report

The ECS implementation is object oriented compared to a typical data orientated design that is introduced into games engines, such as Unitys ECS system [^1] that they have introduces into their engine. The benefits for using an object orientated design is that it is simpler to implement and to use, as the information can be stored in one location, meaning that users trying to create components will have an easier time create and managing their components. This ECS in the project would better be described as an EC, as it is missing the system that managed the component, instead all data and functions are stored on components. A true ECS would include a system as well, which will allow for the seperation of the component data and the component function [^4].

This ECS implemantation was support by a tutorial to better understand ECS systems [^2], and how they work. This tutorial was useful in explaining the set up of the ECS, as well as linking to sources on template classes, as this was a new data type to understand. Using template to create components is the core idea from this tutorial, which was implemented into the engine, as being able to create a templated component, allowed for easy access of components and the simple addition of different component types. Components would also have to inherit from a base component class in order to function correctly. This system allowed for consistent component architecture and ensured that all components would have the core features, such as an update and a start function, as this would be important for the game loop.

Entities and components were decided to be classes that cannot exist on their own, meaning that an entity can only exist on a scene and a component can only exist on an entity. This allowed for entities and components to be easily stored in places where they should be and allows for the easy deletion of entities and components. Entites also start with a transform and hierarchy component to allow them to perform basic tasks on a scene, such as moving and prevents the user from making mistakes, by forgetting to add these componenets. These components are also key parts of an entity so they should always be added to an entity.

Components come with base functions that exist for all components, as this gives the user freedom to modify each component during run time or during startup, as functions such as disabling components can be useful if a certain aspect of a component needs to be disabled. This feature is used in the 2DGame to disable the physics components on entities that are not the host, to prevent the physics from battling the network updates.

The key improvement for expansion in the ECS system would be to include the system aspect to create a more data-oriented design [^3]. For this current application without the system function is fine, but with the growth of the project with scenes that may have multiple entities and multiple components creating the system for these could greatly increase computation speeds. This is because a traditional ECS with a system included allows for better CPU caching and data can be stored together and prevents it from being split up. Without this data can get scattered around increase the amount of searches that need to be done, which is what the current system uses. This means that the next step for improving the ECS is to implement the system part of it to increase computation speeds.

Another improvement to the ECS could be the implementation of jobs [^5], which is included in this GDC talk. It talks about how jobs can be used to perform long, short or temporary tasks for components. This system helps reduce the complexity of multi-threaded programming, by only using jobs that can only access a copy of data. This could be a further expansion to the ECS system, in which certain tasks on components could be split up into different jobs, allowing for further seperation of a components code and allocating certain areas to certain jobs.

<br>

## Current ECS Architecture

![ECS](ECSDiagram.png) 

This diagram represents how entities and components exist in a scene. An entity is created in a scene and cannot exist outside of a scene. Componenets follow a similar architecure, as they cannot exist outside of an entity and are directly created in an entity when added. This creates a simple structure in which each class exists in another and is create and destroyed from the class is exists within, meaning that entities are created and destroyed from the scene, and components are create and deleted in entities. This also helps prevent any memory issues, as this prevents leaving any random entities or components behind during clean up and will clean everything up on scene destruction.

![ECS Expansion](ECSExpansion.png)

This diagram represents how the ECS would function with the system aspect included. It shows a very similar pattern, but the system interacts with the component to update the components instead of the components updating their own values. The system should contain all the components functions and should easily index the function depending on the component ID.

## Revisions/Updates

| Revision								  | Description 		              |
|-----------------------------------------------|---------------------------------------------|
| [06/03/2026] Version 1.0.0              | ECS implemented with base function calls to allow for adding and getting components                                 |
| [07/03/2026] Version 1.1.0              |  Entities now start with a Transform component and components can be enabled/ disabled                    |
| [09/03/2026] Version 1.2.0 |Documentation updated and entities now private. Added function call to get components entity  |
| [10/03/2026] Version 1.3.0 |Entities are now created in scenes, similar to how components are created in entities.  |
| [12/03/2026] Version 1.3.1 |Documentation updated to match all current systems |
|[12/05/2025] Version 2.0.0 |  Documentation finished|
<br>


>Class and document done by: [Reece Maclachlan], [m016475n@student.staffs.ac.uk]&#xa0;&#xa0;&#xa0;\|&#xa0;&#xa0;&#xa0;First created: [06/03/2026]&#xa0;&#xa0;&#xa0;\|&#xa0;&#xa0;&#xa0;Last updated: [12/05/2026].

## References
[^1]: https://unity.com/ecs
[^2]: https://www.nvriezen.nl/tutorials/ecs-tutorial-part-1
[^3]: https://austinmorlan.com/posts/entity_component_system/
[^4]: https://www.umlboard.com/design-patterns/entity-component-system.html
[^5]: https://www.gdcvault.com/play/1024839/Job-System-Entity-Component-System
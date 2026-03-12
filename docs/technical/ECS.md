
# namespace: [PEngine]; classes: [Entity] [Component]

## Overview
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
<br>

## Revisions/Updates

| Revision								  | Description 		              |
|-----------------------------------------------|---------------------------------------------|
| [06/03/2026] Version 1.0.0              | ECS implemented with base function calls to allow for adding and getting components                                 |
| [07/03/2026] Version 1.1.0              |  Entities now start with a Transform component and components can be enabled/ disabled                    |
| [09/03/2026] Version 1.2.0 |Documentation updated and entities now private. Added function call to get components entity  |
| [10/03/2026] Version 1.3.0 |Entities are now created in scenes, similar to how components are created in entities.  |
| [12/03/2026] Version 1.3.1 |Documentation updated to match all current systems |
<br>


>Class and document done by: [Reece Maclachlan], [m016475n@student.staffs.ac.uk]&#xa0;&#xa0;&#xa0;\|&#xa0;&#xa0;&#xa0;First created: [06/03/2026]&#xa0;&#xa0;&#xa0;\|&#xa0;&#xa0;&#xa0;Last updated: [12/03/2026].
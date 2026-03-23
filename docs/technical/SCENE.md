# namespace: PEngine; class(es): [Scene]

## Overview

| Copyable | Movable | Component |

The Scene class contains all objects included in a loaded level or screen, containing a vector of root entities which can be added to. Scene is responsible for calling the update function of all objects contained within it.

## Types
All types should be in PEngine

| Types                       | Meaning                                                       |
|-----------------------------|---------------------------------------------------------------|
| Scene             | Contains all objects included in a given level or screen, as well as functionality for updating, drawing and adding them.                                            |

## Functions

| public Transform Functions          | Job                                               |
|-----------------------------------------|---------------------------------------------------|
| void Update (float deltaTime)          | Iterates through all objects in the Scene, calling their Update functions. |
| void Translate (GPUHandle commandBuffer, uint32_t frameIndex)           | Iterates through all objects in the scene, rendering them to the screen.                |
| Entity* AddEntity ()                 | Creates a new Entity and adds it to the Scene's root entity vector.                |
| Entity* AddEntity (Entity* parent)                 | Creates a new Entity and adds it to the parent Entity's children vector. Also supports adding Entity to Scene's root Entity vector if the passed argument is nullptr.                |


## Revisions/Updates

| Revision								  | Description % Rationale				              |
|-----------------------------------------|---------------------------------------------------|
| [16/03/26] AddEntity functionality expanded           | AddEntity now has an overload to support adding entities to the root entity vector without requiring nullptr to be passed.        			  |


## Relevant Sources

>Section Owner: [Luke Coulson], [c019950l@student.staffs.ac.uk] | First Created: [23/03/2026] Last Updated: [23/03/2026].
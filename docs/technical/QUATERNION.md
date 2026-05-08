# namespace: PEngine; class(es): [Quatarnion]

## Overview

| Copyable | Movable | 

The Quaternion class contains its Entity's parent and children entities, and contains functions to change them.

## Types
All types should be in PEngine

| Types                       | Meaning                                                       |
|-----------------------------|---------------------------------------------------------------|
| Hierarchy             | Contains its Entity's parent and children entities and functions to change them.                                           |

## Functions

| public Transform Functions          | Job                                               |
|-----------------------------------------|---------------------------------------------------|
| void SetParent (Entity* parent)          | Changes this entity's parent, removes this entity from its previous parents' vector of children, and adds this entity to its new parent's vector of children.                   |
| void AddChild (Entity* child)                 | Adds the passed Entity to the children vector. This should not be called directly, use SetParent instead.               |
| void RemoveChild (Entity* child)                 | Removes the passed Entity from the children vector. This should not be called directly, use SetParent instead.               |
| Entity* GetParent ()                 | Returns this entity's parent entity.                |
| std::vector<Entity*> GetChildren ()                 | Returns a vector of this entity's children entities.                |



## Revisions/Updates

| Revision								  | Description % Rationale				              |
|-----------------------------------------|---------------------------------------------------|
| [16/03/26] SetParent functionality expanded          | Now handles all instances of the Entity being stored in old and new parent entities. This removes the possibility for multiple entities to erroneously contain the same entity in their children vectors.       			  |


## Relevant Sources
https://docs.unity3d.com/6000.4/Documentation/ScriptReference/Quaternion.html

>Section Owner: [Luke Coulson], [c019950l@student.staffs.ac.uk] | First Created: [16/04/2026] Last Updated: [16/04/2026].
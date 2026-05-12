# namespace: PEngine; class(es): [Hierarchy]

## Overview

| Copyable | Movable | Component |

The Hierarchy component class contains its Entity's parent and children entities, and contains functions to change them. This component works closely with the transform component, and is mostly redundant without transform's existence alongside it. See TRANSFORM.md for more information.

## Types
All types should be in PEngine

| Types                       | Meaning                                                       |
|-----------------------------|---------------------------------------------------------------|
| Hierarchy             | Contains its Entity's parent and children entities and functions to change them.                                           |

## Functions

| public Hierarchy Functions          | Job                                               |
|-----------------------------------------|---------------------------------------------------|
| void SetParent (std::shared_ptr&lt;Entity&gt; parent)          | Changes this entity's parent, removes this entity from its previous parents' vector of children, and adds this entity to its new parent's vector of children.                   |
| std::shared_ptr&lt;Entity&gt; GetParent ()                 | Returns this entity's parent entity.                |
| std::vector&lt;std::shared_ptr&lt;Entity&gt;&gt; GetChildren ()                 | Returns a vector of this entity's children entities.                |
| std::shared_ptr&lt;Scene&gt; GetScene ()                 | Returns the scene the hierarchy component's entity belongs to.                |
| void SetScene (std::shared_ptr&lt;Scene&gt; scene)                 | Sets the scene the hierarchy component's entity belongs to. This should never be manually set.                |
| void RemoveChild (std::shared_ptr&lt;Entity&gt; child)                 | Removes the passed Entity from the children vector. This should not be called directly, use SetParent instead.               |

| private Hierarchy Functions          | Job                                               |
|-----------------------------------------|---------------------------------------------------|
| void AddChild (std::shared_ptr&lt;Entity&gt; child)                 | Adds the passed Entity to the children vector. This should not be called directly, use SetParent instead.               |


## Revisions/Updates

| Revision								  | Description % Rationale				              |
|-----------------------------------------|---------------------------------------------------|
| [16/03/26] SetParent functionality expanded          | Now handles all instances of the Entity being stored in old and new parent entities. This removes the possibility for multiple entities to erroneously contain the same entity in their children vectors.       			  |
| [20/04/26] AddChild and RemoveChild made private         | AddChild and RemoveChild have been changed from public to private and cannot be called outside the class. SetParent should be used instead.     			  |
| [20/04/26] SetScene and GetScene added         | Added functions to set and get the scene the hierarchy's entity belongs to.     			  |
| [20/04/26] Entities now properly removed from root entity list        | Added checks to ensure entities given a parent do not get added to or left in the root entity list.     			  |

## Critical Reflection

The scope of this component is narrow, and as such there is not a vast amount to criticise. However, as progress continued on this component and transform as well as the engine as a whole it became increasingly clear that there is little benefit to splitting the transform and hierarchy into separate components. This is discussed more in depth in TRANSFORM.md.

## Relevant Sources
https://docs.unity3d.com/6000.3/Documentation/ScriptReference/Transform.html

>Section Owner: [Luke Coulson], [c019950l@student.staffs.ac.uk] | First Created: [26/03/2026] Last Updated: [20/04/2026].
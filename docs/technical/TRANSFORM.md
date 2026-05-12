# namespace: PEngine; class(es): [Transform]

## Overview

| Copyable | Movable | Component |

The Transform component class contains all data pertaining to its Entity's position, rotation and scale in local space and world space. It also contains functions to return both local and world transform data as well as to change local transform data, however does not include ways to directly change world transform data. One of each local and world transform matrix is also included, which can be accessed.

The functions available to change Transform data from outside by design only allow direct changes to the individual position, orientation, and scale variables instead of directly manipulating the transform matrix itself. This allows for get functions to directly access the data required rather than needing to decompose the matrix each time, a costly process. A trade-off of this approach is that matrices will need rebuilding from scratch when necessary. The amount of rebuilds calculated is reduced by implementing a dirty flag system combined with lazy rebuilding logic. The transform's implementation currently only rebuilds matrices when not doing so would result in outdata information being returned, meaning several changes can be made to a Transform and only needing the local matrix to be rebuilt once. Each Transform matrix is always rebuilt once in its update to take advantage of caching to a degree and to ensure all Transforms are up to date before rendering begins.

Throughout various parts of the Transform's implementation, checks are required to catch instances where the entity may not have a Hierarchy component or be a root object with no parent. 

All created entities have a Transform attached to them and does not need to be added manually. This component can be removed, however it is not advised to do so.

## Types

| Types                       | Meaning                                                       |
|-----------------------------|---------------------------------------------------------------|
| Transform             | Contains local space information and matrices, as well as functions for accessing and changing them.                                            |

## Functions

| public Transform Functions          | Job                                               |
|-----------------------------------------|---------------------------------------------------|
| void Update (float deltaTime)          | Calls both world local matrix rebuild functions regardless of their current clean/dirty state.                   |
| void TranslateLocal (vec3 translator)                 | Changes the entity's position in local space by the passed vector's values.                |
| void SetLocalPosition (vec3 translator)                 | Sets the entity's position in local space to the passed vector's values.                |
| void RotateLocal (vec3 rotator)                 | Rotates the entity in local space by the passed vector's values. The passed vec3 is converted to quaternions internally.                |
| void SetLocalOrientationEuler (vec3 newOrientation)                 | Sets the orientation of the transform's entity in local space to the passed vector's values. The passed vec3 is converted to quaternions internally.                |
| void SetLocalOrientationEuler (quat newOrientation)                 | Sets the orientation of the transform's entity in local space to the passed quaternion's values.
| void ScaleLocal (vec3 scalar)                 | Multiplies the entity's scale in local space by the passed vector's values.                |
| void SetLocalScale (vec3 newScale)                 | Sets the scale of the transform's entity in local space to the passed vector's values.                |
| vec3 GetWorldPosition ()                 | Returns the entity's position in world space.                |
| vec3 GetLocalPosition ()                 | Returns the entity's position in local space.                |
| quat GetWorldOrientationQuat ()                 | Returns the entity's orientation in world space as a quaternion.                |
| vec3 GetWorldOrientationEuler ()                 | Returns the entity's orientation in world space as a vec3.                |
| vec3 GetLocalOrientationQuat ()                 | Returns the entity's orientation in local space as a quaternion.                |
| vec3 GetLocalOrientationEuler ()                 | Returns the entity's orientation in local space as a vec3.                |
| vec3 GetWorldScale ()                 | Returns the entity's scale in world space.                |
| vec3 GetLocalScale ()                 | Returns the entity's scale in local space.                |
| mat4 GetLocalTransformMatrix ()                 | Returns the entity's transform matrix representing its position, rotation, and scale in local space.                |
| mat4 GetWorldTransformMatrix ()                 | Returns the entity's transform matrix representing its position, rotation, and scale in world space.                |

| protected Transform Functions          | Job                                               |
|-----------------------------------------|---------------------------------------------------|
| void WorldDirty ()          | Recursive function, sets the m_worldDirty of this transform to true, and calls WorldDirty of all child transforms of this transform's entity. This marks all affected transforms as dirty, meaning that when access is requested the contained transform data will be updated before being returned to the accessor.                |

| private Transform Functions          | Job                                               |
|-----------------------------------------|---------------------------------------------------|
| void LocalDirty ()          | Sets the m_localDirty of this transform to true and calls this transform's WorldDirty.                 |
| void CheckDirty ()          | Checks the states of m_localDirty and m_worldDirty. If m_localDirty is true RebuildLocalTransformMatrix is called, and if m_worldDirty is true RebuildWorldTransformMatrix is called.                 |
| void RebuildLocalTransformMatrix ()          | Builds a new matrix to be stored in m_localTransformMatrix by multiplying three individual matrices, each containing one of position, orientation, and scale. Following glm convention, this calculation is done in the order of position * orientation * scale.                |
| void RebuildWorldTransformMatrix ()          | Builds a new matrix to be stored in m_worldTransformMatrix by accessing the parent Transform's GetWorldTransformMatrix and multiplying it by this Transform's m_localTransformMatrix. In cases where the entity has no parent or its Hierarchy component has been removed, the world matrix is set to the local matrix. This function can become costly in deeper scene graphs, as in order to access the parent Transform's world matrix it first needs to be checked for whether it is dirty, calling its own RebuildWorldMatrix if true.           |


## Variables
| private variable definitions   | what it does                                | Default Value |
|-----------------------------------------------|---------------------------------------------|---------------|
| bool m_localDirty        | Tracks if local Transform data has changed since the local transform matrix was last rebuilt.       | true            |
| bool m_worldDirty          | Tracks if local transform data any parent's world Transform data has changed since the world transform matrix was last rebuilt. | true |
| glm::vec3 m_position          | Stores this transform's position in local space | 0, 0, 0 |
| glm::quat m_orientation          | Stores this transform's orientation in local space | glm::identity&lt;glm::quat&gt;() |
| glm::vec3 m_scale          | Stores this transform's scale in local space | 1, 1, 1 |
| glm::mat4 m_localTransformMatrix          | Stores this transform's local transform matrix | glm::mat4(1) |
| glm::mat4 m_worldTransformMatrix          | Stores this transform's world transform matrix | glm::mat4(1) |



## Revisions/Updates

| Revision								  | Description % Rationale				              |
|-----------------------------------------|---------------------------------------------------|
| [09/03/26] Added - Dirty flags added           | Transform's local and world matrices now rebuilt when flag is set to dirty, also setting childrens' flags to dirty so their world matrix is rebuilt (but not local).   |
| [26/03/26] Bugfix - Dirty flags now correctly set to false           | Once the transform changed flags were set to true to trigger matrix rebuilding they were never set to false, resulting in unnecessary matrix rebuilds.    |
| [26/03/26] Added - GetLocalPosition and GetLocalScale           | GetPosition and GetScale now return the entity's position and scale in world space, rather than local space. Previous functionality has been moved to GetLocalPosition and GetLocalScale.   |
| [26/03/26] Changed - SetPosition and SetScale           | Renamed to SetLocalPosition and SetLocalScale. New SetPosition and SetScale functions have been defined but are either broken or not implemented.   |
| [26/03/26] Changed - FlagChildren           | Renamed to FlagThisAndChildren. Now a recursive function, flags itself and calls this function for each of its children.   |
| [26/03/26] Changed - Matrices now built using quaternions          | RebuildLocalTransform reworked to use quaternions to store rotation rather than three vectors. Also refactored the function.   |
| [28/04/26] Removed - Flagging removed          | Transform matrices are no longer rebuilt if a flag is dirty, instead rebuilding every matrix every update to take advantage of hardware cache optimisations.    |
| [30/04/26] Changed - Set functions now directly manipulate the transform matrix          | Set functions now directly apply the desired changes to the matrices, removing the necessity for them to be rebuilt every update. Get functions decompose the respective matrix to return the desired value.  |
| [05/05/26] Changed - Set functions now change corresponding vectors and quaternions          | Set functions now apply the desired changes to a position vector, orientation quaternion, and scale vector, with matrices being rebuilt every frame regardless of changes.  |
| [06/05/26] Removed - Set world position, rotation, scale removed          | All changes to Transform information should now be done through changes to the entity's local Transform. |
| [08/05/26] Added - Flagging reimplemented in an improved manner          | As well as matrices rebuilding every update, local and world dirty flags are set when their respective Transform matrix is out of date due to updated position, orientation, or scale. Matrices are then updated lazily when stale Transform data is accessed.   |
| [08/05/26] Changed - Most functions renamed for clarity          | All functions that get or set local or world transform data have been renamed to more clearly denote whether they access local or world transform data. In the case of orientation, functions accepting or returning vector3 or quaternion data types are labeled as such.   |

## Critical Reflection
While the current implementation works, there are several areas in the transform and related hierarchy component that can be improved that would result in a more efficient scene graph. The most obvious improvement is to merge the hierarchy component's functionality into the transform, as is standard in modern game engines, such as Unity (1). Originally these two components were made separate with the thought that certain elements, such as UI elements, would benefit from a hierarchy component but would have no need for a transform component, instead using a UI-specific alternative. This approach proved to have larger drawbacks than the potential benefits gained from separation. In its current implementation, the transform often needs to access its parent or children, and to do this entity->GetComponent&lt;Hierarchy&gt; is called each time to access the hierarchy which contains this information. Often times the transform of the entity of that hierarchy is needed, in which case entity->GetComponent&lt;Transform&gt; is called as well. The memory access times often required to access components using this method is large enough to outweigh potential benefits, especially when taking into account scenarios where recursive function calls may need to cascade up or down the scene graph in this manner. Adding hierarchy data to the transform component would completely negate the need to make these GetComponent calls, likely resulting in significant performance gains.

To reduce the number of matrix rebuilds, a dirty flag pattern is implemented where matrices are only rebuilt when they are required, such as in cases where multiple physics events may occur and impact a single transform. While this dirty flag system is successful in reducing unnecessary recalculation, this may come at the expense of data fetch time by including boolean checks each time transform information needs to be accessed. 



## Relevant Sources
1 - https://docs.unity3d.com/6000.3/Documentation/ScriptReference/Transform.html
2 - https://www.brainvoyager.com/bv/doc/UsersGuide/CoordsAndTransforms/SpatialTransformationMatrices.html
3 - https://gameprogrammingpatterns.com/dirty-flag.html
4 - https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/Components/IPrimitiveComponent/MarkRenderStateDirty?application_version=5.5
5 - https://www.youtube.com/watch?v=rX0ItVEVjHc


>Section Owner: [Luke Coulson], [c019950l@student.staffs.ac.uk] | First Created: [09/03/2026] Last Updated: [12/05/2026].
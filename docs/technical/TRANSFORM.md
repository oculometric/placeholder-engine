# namespace: PEngine; class(es): [Transform]

## Overview

| Copyable | Movable | Component |

The Transform component class contains all data pertaining to its Entity's position, rotation and scale in local space and world space. It also contains functions to return both local and world transform data as well as to change local transform data, however does not include ways to directly change world transform data. One of each local and world transform matrix is also included, which can be accessed. A dirty flag system ensures that all returned data is up to date as of the most recent changes to the transform.

## Types
All types should be in PEngine

| Types                       | Meaning                                                       |
|-----------------------------|---------------------------------------------------------------|
| Transform             | Contains local space information and matrices, as well as functions for manipulating them.                                            |

## Functions

| public Transform Functions          | Job                                               |
|-----------------------------------------|---------------------------------------------------|
| void Update (float deltaTime)          | Checks if transform data has changed, rebuilding its local and world matrices and its children's world matrices if it has.                   |
| void TranslateLocal (vec3 translator)                 | Changes the position in local space by the passed vector's values.                |
| void SetLocalPosition (vec3 translator)                 | Sets the position in local space to the passed vector's values.                |
| void SetPosition (vec3 translator)                 | Sets the position in world space to the passed vector's values. CURRENTLY BROKEN               |
| void Rotate (vec3 rotator)                 | Rotates the transform's entity in local space by the passed vector's values.                |
| void SetOrientation (vec3 rotator)                 | Sets the orientation of the transform's entity in local space to the passed vector's values.                |
| void ChangeScale (vec3 scalar)                 | Scales the transform's entity in local space by the passed vector's values.                |
| void SetLocalScale (vec3 scalar)                 | Sets the scale of the transform's entity in local space to the passed vector's values.                |
| void SetScale (vec3 scalar)                 | Sets the scale of the transform's entity in world space to the passed vector's values.   NOT IMPLEMENTED             |
| void SetInheritsParentTransform (bool inheritsParentTransform)                 | Determines whether the transform's world space is affected by its parent's. True = it is affected.         |
| vec3 GetPosition ()                 | Returns the entity's position in world space.                |
| vec3 GetLocalPosition ()                 | Returns the entity's position in local space.                |
| vec3 GetRotation ()                 | Returns the entity's rotation in local space.                |
| vec3 GetScale ()                 | Returns the entity's scale in world space.                |
| vec3 GetLocalScale ()                 | Returns the entity's scale in local space.                |
| mat4 GetLocalTransformMatrix ()                 | Returns the entity's transform matrix representing its position, rotation, and scale in local space.                |
| mat4 GetWorldTransformMatrix ()                 | Returns the entity's transform matrix representing its position, rotation, and scale in world space.                |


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

## Relevant Sources
https://docs.unity3d.com/6000.3/Documentation/ScriptReference/Transform.html
https://www.brainvoyager.com/bv/doc/UsersGuide/CoordsAndTransforms/SpatialTransformationMatrices.html

>Section Owner: [Luke Coulson], [c019950l@student.staffs.ac.uk] | First Created: [09/03/2026] Last Updated: [12/05/2026].
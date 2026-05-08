# namespace: PEngine; class(es): [Transform]

## Overview

| Copyable | Movable | Component |

The Transform component class contains all data pertaining to its Entity's position, rotation and scale in local space, as well as functions to modify these values. It also stores its local space and world space matrices.

## Types
All types should be in PEngine

| Types                       | Meaning                                                       |
|-----------------------------|---------------------------------------------------------------|
| Transform             | Contains local space information and matrices, as well as functions for manipulating them.                                            |

## Functions

| public Transform Functions          | Job                                               |
|-----------------------------------------|---------------------------------------------------|
| void Update (float deltaTime)          | Checks if transform data has changed, rebuilding its local and world matrices and its children's world matrices if it has.                   |
| void Translate (vec3 translator)                 | Changes the position in local space by the passed vector's values.                |
| void SetLocalPosition (vec3 translator)                 | Sets the position in local space to the passed vector's values.                |
| void SetLocalPosition (vec3 translator)                 | Sets the position in world space to the passed vector's values. CURRENTLY BROKEN               |
| void RotateLocal (vec3 rotator)                 | RotateLocals the transform's entity in local space by the passed vector's values.                |
| void SetLocalOrientationEuler (vec3 rotator)                 | Sets the orientation of the transform's entity in local space to the passed vector's values.                |
| void ChangeScale (vec3 scalar)                 | Scales the transform's entity in local space by the passed vector's values.                |
| void SetLocalScale (vec3 scalar)                 | Sets the scale of the transform's entity in local space to the passed vector's values.                |
| void SetLocalScale (vec3 scalar)                 | Sets the scale of the transform's entity in world space to the passed vector's values.   NOT IMPLEMENTED             |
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
| [09/03/26] Transform Rebuilds Changed           | Transform's local and world matrices now rebuilt when flag is set to dirty, also setting childrens' flags to dirty so their world matrix is rebuilt (but not local).   |
| [26/03/26] Bugfix - transform changed flags now correctly set to false           | Once the transform changed flags were set to true to trigger matrix rebuilding they were never set to false, resulting in unnecessary matrix rebuilds.    |
| [26/03/26] Addition - GetLocalPosition and GetLocalScale           | GetPosition and GetScale now return the entity's position and scale in world space, rather than local space. Previous functionality has been moved to GetLocalPosition and GetLocalScale.   |
| [26/03/26] Change - SetLocalPosition and SetLocalScale           | Renamed to SetLocalPosition and SetLocalScale. New SetLocalPosition and SetLocalScale functions have been defined but are either broken or not implemented.   |
| [26/03/26] Change - FlagChildren           | Renamed to FlagThisAndChildren. Now a recursive function, flags itself and calls this function for each of its children.   |
| [26/03/26] Change - Matrices now built using quaternions          | RebuildLocalTransform reworked to use quaternions to store rotation rather than three vectors. Also refactored the function.   |


## Relevant Sources
https://docs.unity3d.com/6000.3/Documentation/ScriptReference/Transform.html
https://www.brainvoyager.com/bv/doc/UsersGuide/CoordsAndTransforms/SpatialTransformationMatrices.html

>Section Owner: [Luke Coulson], [c019950l@student.staffs.ac.uk] | First Created: [12/03/2026] Last Updated: [26/03/2026].
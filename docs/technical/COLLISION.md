<style>
    t { color: #3aebc4ff }
    b { font-weight: inherit; color: #548efaff }
    y { color: #e6ffabff }
    g { color: #b3b3b3ff }
</style>

# <b>namespace</b>: PEngine; <b>class</b>(<b>es</b>): <t>Contact</t>, <t>CollisionData</t>, <t>Primitive</t>, <t>BoundingSphere</t>, <t>AABB</t>, <t>OBB</t>, <t>Plane</t>, <t>CollisionDetector</t>, <t>CollisionResolver</t>

## Overview

Contains all of the collision behaviour for the engine

## Types

All types should be in PEngine

| Types                                   | Meaning                                                           |
| --------------------------------------- | ----------------------------------------------------------------- |
| _<b>class</b>_ <t>Contact</t>           | Resolves and stores data about collision between two points       |
| _<b>class</b>_ <t>CollisionData</t>     | Keeps data about a number of contacts involved in collision       |
| _<b>class</b>_ <t>Primitive</t>         | A parent class for all collider types                             |
| _<b>class</b>_ <t>BoundingSphere</t>    | Spherical colliders                                               |
| _<b>class</b>_ <t>AABB</t>              | Box colliders which remain aligned to the major axes of the scene |
| _<b>class</b>_ <t>OBB</t>               | Box colliders which may be oriented freely                        |
| _<b>class</b>_ <t>Plane</t>             | Colliders which occupy a plane                                    |
| _<b>class</b>_ <t>CollisionDetector</t> | Detects collisions which are happening in the scene               |
| _<b>class</b>_ <t>CollisionResolver</t> | Resolves the collisions                                           |

## Functions

| <b>public <t>Contact</t> class</b> definitions                                                                                 | Job                                                        |
| ------------------------------------------------------------------------------------------------------------------------------ | ---------------------------------------------------------- |
| <b>void</b> <y>SetBodyData</y>(std::<t>weak_ptr</t><<t>Particle</t>> <g>a</g>, std::<t>weak_ptr</t><<t>Particle</t>> <g>b</g>) | Sets weak pointers to the bodies involved in the collision |
| <b>float</b> <y>GetPenetration</y>()                                                                                           | Returns the penetration depth of the collision             |
| <b>void</b> <y>ResolveCollision</y>(<b>float</b> <g>deltaTime</g>)                                                             | Resolves the full collision                                |

| <b>private <t>Contact</t> class</b> definitions                           | Job                                                                                                                    |
| ------------------------------------------------------------------------- | ---------------------------------------------------------------------------------------------------------------------- |
| <b>void</b> <y>ResolveVelocity</y>(<b>float</b> <g>deltaTime</g>)         | Resolves the velocity of the collision                                                                                 |
| <b>void</b> <y>ResolveInterpenetration</y>(<b>float</b> <g>deltaTime</g>) | Resolves the interpenetration of the collision                                                                         |
| <b>void</b> <y>MakeOrthonormalBasis</y>()                                 | Creates an orthonormal rotation matrix based on the contact normal to convert contact coordinates to world coordinates |

| <b>public <t>CollisionData</t> class</b> definitions  | Job                                                                       |
| ----------------------------------------------------- | ------------------------------------------------------------------------- |
| <y>CollisionData</y>(<b>int</b> <g>totalContacts</g>) | Constructs collision data capable of storing the given number of contacts |

| <b>public <t>Primitive</t> class</b> definitions                                                       | Job                                                                 |
| ------------------------------------------------------------------------------------------------------ | ------------------------------------------------------------------- |
| <b>virtual</b> glm::<t>vec3</t> <y>GetPosition</y>()                                                   | Returns the position of the collider                                |
| std::<t>shared_ptr</t><<t>Particle</t>> <y>GetBody</y>()                                               | Returns the body that the collider is attached to                   |
| <y>Primitive</y>()                                                                                     | Constructs a primitive attached to no body and with no offset       |
| <y>Primitive</y>(std::<t>shared_ptr</t><<t>Particle</t>> <g>body</g>, glm::<t>dmat4</t> <g>offset</g>) | Constructs a primitive attached to given body and with given offset |
| <y>~Primitive</y>()                                                                                    | Destroys the primitive, clearing its body                           |

| <b>public <t>BoundingSphere</t> class</b> definitions                                                                                   | Job                                                                               |
| --------------------------------------------------------------------------------------------------------------------------------------- | --------------------------------------------------------------------------------- |
| <b>float</b> <y>GetRadius</y>()                                                                                                         | Returns the radius of the collider                                                |
| <y>BoundingSphere</y>(std::<t>shared_ptr</t><<t>Particle</t>> <g>body</g>, glm::<t>dmat4</t> <g>offset</g>, <b>float</b> <g>radius</b>) | Constructs a bounding sphere attached to given body, with given offset and radius |

| <b>public <t>AABB</t> class</b> definitions                                                                                        | Job                                                                                             |
| ---------------------------------------------------------------------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------- |
| glm::<t>vec3</t> <y>GetHalfSize</y>()                                                                                              | Returns the half size (extent either side of the centre) of the collider                        |
| glm::<t>vec3</t> <y>GetPosition</y>() <b>override</b>                                                                              | Returns the position of the collider                                                            |
| <y>AABB</y>(std::<t>shared_ptr</t><<t>Particle</t>> <g>body</g>, glm::<t>vec3</t> <g>offset</g>, glm::<t>vec3</t> <g>halfSize</g>) | Constructs an axis-aligned bounding box attached to given body, with given offset and half size |

| <b>public <t>OBB</t> class</b> definitions                                                                                         | Job                                                                                             |
| ---------------------------------------------------------------------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------- |
| glm::<t>vec3</t> <y>GetHalfSize</y>()                                                                                              | Returns the half size (extent either side of the centre) of the collider                        |
| <y>OBB</y>(std::<t>shared_ptr</t><<t>Particle</t>> <g>body</g>, glm::<t>dmat4</t> <g>offset</g>, glm::<t>vec3</t> <g>halfSize</g>) | Constructs an axis-aligned bounding box attached to given body, with given offset and half size |

| <b>public <t>CollisionDetector</t> class</b> definitions                                                                                                           | Job                                                                                                                                                           |
| ------------------------------------------------------------------------------------------------------------------------------------------------------------------ | ------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| <b>bool</b> <y>SphereSphere</y>(<b>const</b> <t>BoundingSphere</t>& <g>a</g>, <b>const</b> <t>BoundingSphere</t>& <g>b</g>, <t>CollisionData</t>\* <g>data</g>)    | Performs a collision test between two spheres and adds a contact to the passed data                                                                           |
| <b>bool</b> <y>SphereHalfSpace</y>(<b>const</b> <t>BoundingSphere</t>& <g>sphere</g>, <b>const</b> <t>Plane</t>& <g>plane</g>, <t>CollisionData</t>\* <g>data</g>) | Performs a collision test between a sphere and a half space (a plane with infinite depth beyond it) and adds a contact to the passed data                     |
| <b>bool</b> <y>AABBSphere</y>(<b>const</b> <t>BoundingSphere</t>& <g>sphere</g>, <b>const</b> <t>AABB</t>& <g>box</g>, <t>CollisionData</t>\* <g>data</g>)         | Performs a collision test between a sphere and an axis-aligned bounding box and adds a contact to the passed data                                             |
| <b>bool</b> <y>AABBHalfSpace</y>(<b>const</b> <t>AABB</t>& <g>box</g>, <b>const</b> <t>Plane</t>& <g>plane</g>, <t>CollisionData</t>\* <g>data</g>)                | Performs a collision test between an axis-aligned bounding box and a half space (a plane with infinite depth beyond it) and adds a contact to the passed data |
| <b>bool</b> <y>OBBHalfSpace</y>(<b>const</b> <t>OBB</t>& <g>box</g>, <b>const</b> <t>Plane</t>& <g>plane</g>, <t>CollisionData</t>\* <g>data</g>)                  | Performs a collision test between an oriented bounding box and a half space (a plane with infinite depth beyond it) and adds contacts to the passed data      |
| <b>bool</b> <y>TestAABBAABB</y>(<b>const</b> <t>AABB</t>& <g>a</g>, <b>const</b> <t>AABB</t>& <g>b</g>)                                                            | Performs an overlap test between two axis-aligned bounding boxes data                                                                                         |
| <y>CollisionDetector</y>()                                                                                                                                         | Default constructor                                                                                                                                           |
| <y>~CollisionDetector</y>()                                                                                                                                        | Default deconstructor                                                                                                                                         |

| <b>public <t>CollisionResolver</t> class</b> definitions                                                                                                | Job                                                                       |
| ------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------- |
| <b>void</b> <y>SetIterations</y>(<b>unsigned int</b> <g>iterations</g>)                                                                                 | Changes the number of iterations that the collision resolver will run for |
| <b>void</b> <y>ResolveCollisions</y>(<t>Collision</t>\* <g>collisionArray</g>, <b>unsigned int</b> <g>numCollisions</g>, <b>float</b> <g>deltaTime</g>) | Resolves all collisions for the scene                                     |
| <y>CollisionResolver</y>(<b>unsigned int</b> <g>iterations</g>)                                                                                         | Constructs the collision resolver                                         |

## Revisions/Updates

All updates, revisions and bug fixes to component go here

| Revision                 | Description % Rationale                                                                                                                                                                                                                                                                                                                               |
| ------------------------ | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| 02/03/2026 Version 0.0.1 | Created physics header and added particle class.                                                                                                                                                                                                                                                                                                      |
| 09/03/2026 Version 0.1.0 | Added force generator interface and force registry. This allows for theoretical implementation of forces but no forces are currently usable.                                                                                                                                                                                                          |
| 09/03/2026 Version 0.1.1 | Acceleration is now not reset every frame. Instead a temporary acceleration is calculated based on applied forces. This allows a constant gravity or similar acceleration to be directly set which remains constant until explicitly changed elsewhere.                                                                                               |
| 09/03/2026 Version 0.1.2 | Added drag force generator.                                                                                                                                                                                                                                                                                                                           |
| 09/03/2026 Version 0.1.3 | Added spring force generator.                                                                                                                                                                                                                                                                                                                         |
| 09/03/2026 Version 0.1.4 | Began adding simple collisions.                                                                                                                                                                                                                                                                                                                       |
| 12/03/2026 Version 0.2.0 | Finished simple collision overhead. Theoretical implementation of collisions is now available, though there are no usable collider approximates.                                                                                                                                                                                                      |
| 12/03/2026 Version 1.0.0 | Gravity is now fully usable.                                                                                                                                                                                                                                                                                                                          |
| 16/03/2026 Version 1.0.1 | Changed pointers associated with the force system to share pointers and weak pointer. This allows for simpler memory management in conjunction with the entity-component system, specifically allowing the force generator component to hold any implementation of force generator. When reset, the existing generator will be deleted as neccessary. |
| 19/03/2026 Version 1.1.0 | Added rigidbody class to begin adding rotation. Uses experimental functions from glm to calculate transformation matrix                                                                                                                                                                                                                               |
| 20/03/2026 Version 1.1.1 | Overrided update on rigidbody to eable it to work like particles. Removed reliance on experimental features of glm to improve longevity                                                                                                                                                                                                               |
| 23/03/2026 Version 1.2.0 | Developed rigidbody further and reworked spring generator to work with rotational force on rigidbodies                                                                                                                                                                                                                                                |
| 25/03/2026 Version 1.2.1 | Fixed setting and getting rotation for rigidbody                                                                                                                                                                                                                                                                                                      |
| 26/03/2026 Version 1.3.0 | Fixed bugs in drag generator and rigidbody. Torques now fully working and bug free                                                                                                                                                                                                                                                                    |
| 29/03/2026 Version 1.3.1 | Renamed GetPositionInWorldSpace and GetPositionInLocalSpace to GetPointInWorldSpace and GetPointInLocalSpace respectively for increased clarity compared to GetPosition                                                                                                                                                                               |

## Relevant Sources

- https://learning.oreilly.com/library/view/game-physics-engine/9780123819765/
- https://learning.oreilly.com/library/view/physics-for-game/9781449361037/
- https://learning.oreilly.com/library/view/building-a-2d/9781484225837/?ar%2F%3Femail=%5Eu
- https://en.cppreference.com/w/cpp/memory/shared_ptr.html
- https://en.cppreference.com/w/cpp/memory/weak_ptr.html
- https://www.opengl-tutorial.org/intermediate-tutorials/tutorial-17-quaternions/
- https://paroj.github.io/gltut/Positioning/Tut08%20Quaternions.html
- https://www.mathworks.com/help/fusion/ref/quaternion.rotvec.html
- https://learning.oreilly.com/library/view/real-time-collision-detection/9781558607323/

> Section Owner: Taiga Hookey, h011067n@student.staffs.ac.uk | First Created: 04/05/2026 Last Updated: 04/05/2026.

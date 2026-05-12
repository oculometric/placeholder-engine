<style>
    t { color: #3aebc4ff }
    b { font-weight: inherit; color: #548efaff }
    y { color: #e6ffabff }
    g { color: #b3b3b3ff }
    l { color : #dbf5c4 }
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

| <b>public <t>Contact</t> class</b> definitions                                                                                              | Job                                                                                                             |
| ------------------------------------------------------------------------------------------------------------------------------------------- | --------------------------------------------------------------------------------------------------------------- |
| <b>void</b> <y>SetBodyData</y>(std::<t>weak_ptr</t><<t>Particle</t>> <g>a</g>, std::<t>weak_ptr</t><<t>Particle</t>> <g>b</g>)              | Sets weak pointers to the bodies involved in the collision                                                      |
| <b>float</b> <y>GetPenetration</y>() <b>const</b>                                                                                           | Returns the penetration depth of the collision                                                                  |
| <b>void</b> <y>SetPenetration</y>(<b>float</b> <g>penetration</g>)                                                                          | Sets the penetration depth of the collision                                                                     |
| glm::<t>vec3</t> <y>GetClosingVelocity</y>()                                                                                                | Returns the closing velocity of the collision                                                                   |
| <b>void</b> <y>SetClosingVelocity</y>(glm::<t>vec3</t> <g>closingVelocity</g>)                                                              | Sets the closing velocity of the collision                                                                      |
| glm::<t>vec3</t> <y>GetRelativeContactPoint</y>(<b>unsigned int</b> <g>i</g>)                                                               | Returns the specified relative contact point of the collision                                                   |
| glm::<t>mat3</t> <y>GetToWorld</y>()                                                                                                        | Returns a matrix to change the basis from local coordinates to world coordinates                                |
| <b>void</b> <y>CalculateDesiredVelocityChange</y>()                                                                                         | Calculates the desired velocity change for the contact                                                          |
| <b>void</b> <y>PrepareCollision</y>()                                                                                                       | Prepares the internal data for the collision                                                                    |
| <b>void</b> <y>ResolveInterpenetration</y>(glm::<t>vec3</t> <g>linearChange</g>[<l>2</l>], glm::<t>vec3</t> <g>angularChange</g>[<l>2</l>]) | Resolves the interpenetration of the collision. Returns the anglar and linear changes in depth for the resolver |
| <b>void</b> <y>ResolveVelocity</y>(glm::<t>vec3</t> <g>linearChange</g>[<l>2</l>], glm::<t>vec3</t> <g>angularChange</g>[<l>2</l>])         | Resolves the velocity of the collision. Returns the anglar and linear changes in velocity for the resolver      |

| <b>private <t>Contact</t> class</b> definitions | Job                                                                                                                    |
| ----------------------------------------------- | ---------------------------------------------------------------------------------------------------------------------- |
| <b>void</b> <y>PrepareVelocity</y>()            | Prepares the closing velocity and desired velocity change for the collision                                            |
| <b>void</b> <y>MakeOrthonormalBasis</y>()       | Creates an orthonormal rotation matrix based on the contact normal to convert contact coordinates to world coordinates |

| <b>public <t>CollisionData</t> class</b> definitions  | Job                                                                       |
| ----------------------------------------------------- | ------------------------------------------------------------------------- |
| <y>CollisionData</y>(<b>int</b> <g>totalContacts</g>) | Constructs collision data capable of storing the given number of contacts |

| <b>public <t>Primitive</t> class</b> definitions                                                       | Job                                                                 |
| ------------------------------------------------------------------------------------------------------ | ------------------------------------------------------------------- |
| <b>virtual</b> glm::<t>vec3</t> <y>GetPosition</y>() <b>const</b>                                      | Returns the position of the collider                                |
| std::<t>shared_ptr</t><<t>Particle</t>> <y>GetBody</y>() <b>const</b>                                  | Returns the body that the collider is attached to                   |
| <y>Primitive</y>()                                                                                     | Constructs a primitive attached to no body and with no offset       |
| <y>Primitive</y>(std::<t>shared_ptr</t><<t>Particle</t>> <g>body</g>, glm::<t>dmat4</t> <g>offset</g>) | Constructs a primitive attached to given body and with given offset |
| <y>~Primitive</y>()                                                                                    | Destroys the primitive, clearing its body                           |

| <b>public <t>BoundingSphere</t> class</b> definitions                                                                                   | Job                                                                               |
| --------------------------------------------------------------------------------------------------------------------------------------- | --------------------------------------------------------------------------------- |
| <b>float</b> <y>GetRadius</y>() <b>const</b>                                                                                            | Returns the radius of the collider                                                |
| <y>BoundingSphere</y>(std::<t>shared_ptr</t><<t>Particle</t>> <g>body</g>, glm::<t>dmat4</t> <g>offset</g>, <b>float</b> <g>radius</b>) | Constructs a bounding sphere attached to given body, with given offset and radius |

| <b>public <t>AABB</t> class</b> definitions                                                                                        | Job                                                                                             |
| ---------------------------------------------------------------------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------- |
| glm::<t>vec3</t> <y>GetHalfSize</y>() <b>const</b>                                                                                 | Returns the half size (extent either side of the centre) of the collider                        |
| glm::<t>vec3</t> <y>GetPosition</y>() <b>const</b> <b>override</b>                                                                 | Returns the position of the collider                                                            |
| <y>AABB</y>(std::<t>shared_ptr</t><<t>Particle</t>> <g>body</g>, glm::<t>vec3</t> <g>offset</g>, glm::<t>vec3</t> <g>halfSize</g>) | Constructs an axis-aligned bounding box attached to given body, with given offset and half size |

| <b>public <t>OBB</t> class</b> definitions                                                                                         | Job                                                                                             |
| ---------------------------------------------------------------------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------- |
| glm::<t>vec3</t> <y>GetHalfSize</y>() <b>const</b>                                                                                 | Returns the half size (extent either side of the centre) of the collider                        |
| <y>OBB</y>(std::<t>shared_ptr</t><<t>Particle</t>> <g>body</g>, glm::<t>dmat4</t> <g>offset</g>, glm::<t>vec3</t> <g>halfSize</g>) | Constructs an axis-aligned bounding box attached to given body, with given offset and half size |

| <b>public <t>Plane</t> class</b> definitions                                                                                  | Job                                                                                                                     |
| ----------------------------------------------------------------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------- |
| glm::<t>vec3</t> <y>GetNormal</y>() <b>const</b>                                                                              | Returns the normal of the plane (direction matters as the implemented collision detection treats planes as half spaces) |
| <b>float</b> <y>GetOffset</y>() <b>const</b>                                                                                  | Gets the offset f the plane along its normal                                                                            |
| <y>Plane</y>(std::<t>shared_ptr</t><<t>Particle</t>> <g>body</g>, <b>float</b> <g>offset</g>, glm::<t>vec3</t> <g>normal</g>) | Constructs a plane with given offset and normal (body should be nullptr as planes are not treated as movable bodies)    |

| <b>public <t>CollisionDetector</t> class</b> definitions                                                                                                           | Job                                                                                                                                                           |
| ------------------------------------------------------------------------------------------------------------------------------------------------------------------ | ------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| <b>bool</b> <y>SphereSphere</y>(<b>const</b> <t>BoundingSphere</t>& <g>a</g>, <b>const</b> <t>BoundingSphere</t>& <g>b</g>, <t>CollisionData</t>\* <g>data</g>)    | Performs a collision test between two spheres and adds a contact to the passed data                                                                           |
| <b>bool</b> <y>SphereHalfSpace</y>(<b>const</b> <t>BoundingSphere</t>& <g>sphere</g>, <b>const</b> <t>Plane</t>& <g>plane</g>, <t>CollisionData</t>\* <g>data</g>) | Performs a collision test between a sphere and a half space (a plane with infinite depth beyond it) and adds a contact to the passed data                     |
| <b>bool</b> <y>AABBSphere</y>(<b>const</b> <t>BoundingSphere</t>& <g>sphere</g>, <b>const</b> <t>AABB</t>& <g>box</g>, <t>CollisionData</t>\* <g>data</g>)         | Performs a collision test between a sphere and an axis-aligned bounding box and adds a contact to the passed data                                             |
| <b>bool</b> <y>AABBHalfSpace</y>(<b>const</b> <t>AABB</t>& <g>box</g>, <b>const</b> <t>Plane</t>& <g>plane</g>, <t>CollisionData</t>\* <g>data</g>)                | Performs a collision test between an axis-aligned bounding box and a half space (a plane with infinite depth beyond it) and adds a contact to the passed data |
| <b>bool</b> <y>OBBSphere</y>(<b>const</b> <t>BoundingSphere</t>& <g>sphere</g>, <b>const</b> <t>OBB</t>& <g>box</g>, <t>CollisionData</t>\* <g>data</g>)           | Performs a collision test between a sphere and an oriented bounding box and adds a contact to the passed data                                                 |
| <b>bool</b> <y>OBBHalfSpace</y>(<b>const</b> <t>OBB</t>& <g>box</g>, <b>const</b> <t>Plane</t>& <g>plane</g>, <t>CollisionData</t>\* <g>data</g>)                  | Performs a collision test between an oriented bounding box and a half space (a plane with infinite depth beyond it) and adds contacts to the passed data      |
| <b>bool</b> <y>TestAABBAABB</y>(<b>const</b> <t>AABB</t>& <g>a</g>, <b>const</b> <t>AABB</t>& <g>b</g>)                                                            | Performs an overlap test between two axis-aligned bounding boxes data                                                                                         |
| <b>bool</b> <y>OBBOBB</y>(<b>const</b> <t>OBB</t>& <g>a</g>, <b>const</b> <t>OBB</t>& <g>b</g>, <t>CollisionData</t>\* <g>data</g>)                                | Performs a collision test between two OBBs and adds a contact to the passed data (requires generation of additional contacts to be used for collision)        |
| <y>CollisionDetector</y>()                                                                                                                                         | Default constructor                                                                                                                                           |
| <y>~CollisionDetector</y>()                                                                                                                                        | Default deconstructor                                                                                                                                         |

| <b>public <t>CollisionResolver</t> class</b> definitions                                                                                                                               | Job                                                                       |
| -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------- |
| <b>void</b> <y>SetIterations</y>(<b>unsigned int</b> <g>iterations</g>)                                                                                                                | Changes the number of iterations that the collision resolver will run for |
| <b>void</b> <y>ResolveCollisions</y>(std::<t>vector</t><<t>Contact</t>\*> <g>collisionArray</g>, <b>unsigned int</b> <g>numCollisions</g>, <b>float</b> <g>deltaTime</g>) <b>const</b> | Resolves all collisions for the scene                                     |
| <y>CollisionResolver</y>(<b>unsigned int</b> <g>iterations</g>)                                                                                                                        | Constructs the collision resolver                                         |

| <b>protected <t>CollisionResolver</t> class</b> definitions                                                          | Job                                                           |
| -------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------- |
| <b>void</b> <y>ResolveInterpenetrations</y>(std::<t>vector</t><<t>Contact</t>\*> <g>collisionArray</g>) <b>const</b> | Resolves the interpenetrations by looping through worst-first |
| <b>void</b> <y>ResolveVelocities</y>(std::<t>vector</t><<t>Contact</t>\*> <g>collisionArray</g>) <b>const</b>        | Resolves the velocities by looping through worst-first        |

## Code examples

Creation of contacts (from sphere-sphere collision)

```
Contact* contact = new Contact();
contact->m_contactNormal = normal;
contact->m_contactPoint = aPos + distance / 2.f;
contact->SetPenetration(radSum - length);
contact->SetBodyData(a.GetBody(), b.GetBody());

data->m_contacts.push_back(contact);
data->m_remainingContacts--;
```

Detection of collisions

```
for (std::weak_ptr<ParticleComponent> particle : m_particles)
{
	particle.lock()->UpdateFromTransform(deltaTime);
}

m_data->m_remainingContacts = m_totalCollisions;
m_data->m_contacts.clear();

for (unsigned int i = 0; i < m_spheres.size(); i++)
{
	for (unsigned int j = i + 1; j < m_spheres.size(); j++)
	{
		m_detector->SphereSphere(*m_spheres[i].lock(), *m_spheres[j].lock(), m_data.get());
	}
	for (unsigned int j = 0; j < m_boxes.size(); j++)
	{
		m_detector->AABBSphere(*m_spheres[i].lock(), *m_boxes[j].lock(), m_data.get());
	}
	for (unsigned int j = 0; j < m_obbs.size(); j++)
	{
		m_detector->OBBSphere(*m_spheres[i].lock(), *m_obbs[j].lock(), m_data.get());
	}
	for (unsigned int j = 0; j < m_planes.size(); j++)
	{
		m_detector->SphereHalfSpace(*m_spheres[i].lock(), *m_planes[j].lock(), m_data.get());
	}
}
for (unsigned int i = 0; i < m_boxes.size(); i++)
{
	for (unsigned int j = 0; j < m_planes.size(); j++)
	{
		m_detector->AABBHalfSpace(*m_boxes[i].lock(), *m_planes[j].lock(), m_data.get());
	}
}
for (unsigned int i = 0; i < m_obbs.size(); i++)
{
	for (unsigned int j = 0; j < m_planes.size(); j++)
	{
		m_detector->OBBHalfSpace(*m_obbs[i].lock(), *m_planes[j].lock(), m_data.get());
	}
}
```

Resolution of collisions

```
m_resolver->ResolveCollisions(m_data->m_contacts, m_totalCollisions - m_data->m_remainingContacts, deltaTime);

for (std::weak_ptr<ParticleComponent> particle : m_particles)
{
	particle.lock()->UpdateToTransform();
}
```

## Revisions/Updates

All updates, revisions and bug fixes to component go here

| Revision                 | Description % Rationale                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    |
| ------------------------ | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| 10/04/2026 Version 0.0.1 | Created collision header and structs for sphere and AABB and overlap tests for sphere-sphere and AABB-AABB. AABB has an Update function to resize it from its original size following rotations to attempt to bound the new shape closely.                                                                                                                                                                                                                                                                                                 |
| 12/04/2026 Version 0.0.2 | Added struct for OBB and overlap test for OBB-OBB. Overlap test currently produces false positives roughly 6% of the time due to needing 9 more axes to be certain from sperating-axis tests.                                                                                                                                                                                                                                                                                                                                              |
| 14/04/2026 Version 0.0.3 | Added 9 required axes to make OBB overlap test accurate. Added Contact class to store information about generated collisions.                                                                                                                                                                                                                                                                                                                                                                                                              |
| 16/04/2026 Version 0.1.0 | Folded Collision class from physics header into new Contact. Added CollisionData struct to hold contacts that have been found to collide. Added Primitive class as parent class for all collider types and changed BoundingSphere struct to class to be a child. Added Plane class. Added CollisionDetector class to contain all collision and overlap tests.                                                                                                                                                                              |
| 16/04/2026 Version 0.1.1 | Added function to calculate orthonormal basis for contacts. Began reworking velocity resolution to work with rotations. Fixed bug caused by using abs() instead of std::abs().                                                                                                                                                                                                                                                                                                                                                             |
| 20/04/2026 Version 0.1.2 | Finished reworking velocity resolution to work with rotations. Reworked interpenetration resolution to work with rotations. Added CollisionResolver based on the one previously in the physics header. Fixed constructors for various colliders.                                                                                                                                                                                                                                                                                           |
| 23/04/2026 Version 1.0.0 | Reworked CollisionData to support holding data for all collisions in scene instead of a single collision. This was due to requiring a working collision system to be able to test all previous behaviour rather than making the most robust system initially. Setup default variable values for Contact. Fixed various minor bugs to get working collisions.                                                                                                                                                                               |
| 27/04/2026 Version 1.0.1 | Reworked AABB and OBB to be children of Primitive, moved AABB-AABB overlap test into CollisionDetector class. Added AABB-HalfSpace collision test which returns up to 4 contact points and AABB-Sphere collision test which returns 1 contact point as before. Added OBB-HalfSpace collision test which returns up to 4 contact points like AABB-HalfSpace. These two return more contact points as torques may need to be applied at multiple points where the boxes touch the plane due to how the box is rotated relative to the plane. |
| 30/04/2026 Version 1.0.1 | Modified AABB-Plane to return a single contact point as Planes have been decided to work as floors and walls meaning that they will be axis-aligned and due to being axis-aligned, AABB have also been decided to be used as floors and walls. These collision tests will therefore be more accurate and require less overhead to deal with resting collisions if they use a single contact point.                                                                                                                                         |
| 07/05/2026 Version 1.1.0 | Fixed angular penetration                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                  |
| 09/05/2026 Version 1.2.0 | Reworked collision resolution to use a multiple step process where data is first computed for every contact, then each contact is resolved. This means that partial resolution of a collision by resolving a single contact does not cause the next contact involved in the collision to attempt to overcompensate for the previous.                                                                                                                                                                                                       |
| 10/05/2026 Version 2.0.0 | Reworked the multiple step process to be more in depth and resolve collisions on a worst-first basis. This makes the collisions more stable and efficient. Fixed major bugs with both angular velocity and angular interpenetration resolution to allow angular collisions to work properly.                                                                                                                                                                                                                                               |
| 11/05/2026 Version 2.1.0 | Added a collision test between oriented a bounding box and a sphere. Retrofitted OBB-OBB overlap to generate a contact.                                                                                                                                                                                                                                                                                                                                                                                                                    |
| 12/05/2026 Version 2.1.1 | Fixed OBB-OBB single contact generation. Fixed OBB-Sphere contact.                                                                                                                                                                                                                                                                                                                                                                                                                                                                         |

## Reflective Writings

The collisions ended up being much harder than the base physics behaviour primarily due to a greater dependency on orientation. Other difficult aspects included the seperating axis tests (SATs) for OBB-OBB collision detection and the collision resolution process.

The SATs were specifically difficult to work with as by using multiple sources as research, an attempt was made to do the SATs for the overlap test in the most optimal way possible. This worked, but it meant that the function was much more difficult to retrofit into a test which generates contacts. Ultimately, the OBB-OBB collision did not get fully implemented due to the complexity of generating further contact points beyond the first point generated by the SATs.

A further area for improvement for the collision system would be code to handle resting collisions to make objects resting on other objects more stable instead of visibly bouncing slightly.

## Diagrams

One of the most confusing aspects of the collision system is the collision resolution process due to the nested loops involved. The diagram below breaks this down showing what both the top-level function and the two helper functions involved in this process do. There are three main steps to the process:

- First, the collision data is prepared on the contacts
- Next the interpenetrations are recursively resolved until either no interpenetrations remain or a max iteration count is hit. The same set of contacts may be resolved multiple times due to other contacts forcing them back into penetration
- Finally the velocities are recursively resolved until either no interpenetrations remain or a max iteration count is hit. As with penetrations, the same set of contacts may be resolved multiple times due to other contacts forcing them back into having a closing velocity

![Collision resolution process](ResolveCollisions.png)

## Relevant Sources

Collision detection:

- https://learning.oreilly.com/library/view/real-time-collision-detection/9781558607323/

General overview of game physics:

- https://learning.oreilly.com/library/view/game-physics-engine/9780123819765/
- https://learning.oreilly.com/library/view/physics-for-game/9781449361037/
- https://learning.oreilly.com/library/view/building-a-2d/9781484225837/?ar%2F%3Femail=%5Eu

Sources used to help understanding quaternions:

- https://www.opengl-tutorial.org/intermediate-tutorials/tutorial-17-quaternions/
- https://paroj.github.io/gltut/Positioning/Tut08%20Quaternions.html
- https://www.mathworks.com/help/fusion/ref/quaternion.rotvec.html

Explanation of shared and weak pointers used to understand how to use these for more robust memory management:

- https://en.cppreference.com/w/cpp/memory/shared_ptr.html
- https://en.cppreference.com/w/cpp/memory/weak_ptr.html

> Section Owner: Taiga Hookey, h011067n@student.staffs.ac.uk | First Created: 04/05/2026 Last Updated: 12/05/2026.

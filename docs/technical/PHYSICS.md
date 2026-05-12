<style>
    t { color: #3aebc4ff }
    b { font-weight: inherit; color: #548efaff }
    y { color: #e6ffabff }
    g { color: #b3b3b3ff }
</style>

# <b>namespace</b>: PEngine; <b>struct</b>: ForceRegistration; <b>class</b>(<b>es</b>): <t>Particle</t>, <t>Rigidbody</t>, <t>ForceGenerator</t>, <t>ForceRegistry</t>, <t>DragGen</t>, <t>SpringGen</t>, <t>TorqueGen</t>

## Overview

Contains all of the physical behaviour for the engine

## Types

All types should be in PEngine

| Types                                    | Meaning                                                                                    |
| ---------------------------------------- | ------------------------------------------------------------------------------------------ |
| _<b>struct</b>_ <t>ForceRegistration</t> | Holds pointers to a particle and its associated force generator                            |
| _<b>class</b>_ <t>Particle</t>           | A basic, non-rotating physics body                                                         |
| _<b>class</b>_ <t>Rigidbody</t>          | A specialised form of the particle class which also rotates                                |
| _<b>class</b>_ <t>ForceGenerator</t>     | Interface class for generating forces over a period of time                                |
| _<b>class</b>_ <t>ForceRegistry</t>      | Contains a list of all force registrations, updates the forces for each given registration |
| _<b>class</b>_ <t>DragGen</t>            | A force generator for drag                                                                 |
| _<b>class</b>_ <t>SpringGen</t>          | A force generator for springy forces                                                       |
| _<b>class</b>_ <t>TorqueGen</t>          | A force generator pure torques                                                             |

## Functions

| <b>public <t>Particle</t> class</b> definitions                                                                            | Job                                                                                                            |
| -------------------------------------------------------------------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------------- |
| <b>void</b> <y>SetMass</y>(<b>float</b> <g>mass</g>)                                                                       | Sets the inverse mass by supplying a mass value (1/inverse mass). PASSING 0 WILL CAUSE ISSUES                  |
| <b>void</b> <y>SetInverseMass</y>(<b>float</b> <g>inverseMass</g>)                                                         | Sets the inverse mass directly                                                                                 |
| <b>float</b> <y>GetMass</y>() <b>const</b>                                                                                 | Gets the mass. If inverse mass is 0, also returns 0. INCONSISTENT WITH SET MASS                                |
| <b>float</b> <y>GetInverseMass</y>() <b>const</b>                                                                          | Gets the inverse mass                                                                                          |
| <b>void</b> <y>SetAcceleration</y>(glm::<t>vec3</t> <g>acceleration</g>)                                                   | Sets the acceleration                                                                                          |
| <b>void</b> <y>SetVelocity</y>(glm::<t>vec3</t> <g>velocity</g>)                                                           | Sets the velocity                                                                                              |
| <b>void</b> <y>SetPosition</y>(glm::<t>vec3</t> <g>position</g>)                                                           | Sets the position                                                                                              |
| <b>void</b> <y>SetRestitution</y>(<b>float</b> <g>restitution</g>)                                                         | Sets the restitution for collisions                                                                            |
| <b>float</b> <y>GetRestitution</y>() <b>const</b>                                                                          | Gets the restitution for collisions                                                                            |
| glm::<t>vec3</t> <y>GetAcceleration</y>() <b>const</b>                                                                     | Gets the acceleration                                                                                          |
| glm::<t>vec3</t> <y>GetVelocity</y>() <b>const</b>                                                                         | Gets the velocity                                                                                              |
| glm::<t>vec3</t> <y>GetPosition</y>() <b>const</b>                                                                         | Gets the position                                                                                              |
| <b>void</b> <y>AddForce</y>(glm::<t>vec3</t> <g>force</g>)                                                                 | Adds force using the force accumulation model                                                                  |
| <b>virtual</b> <b>void</b> <y>Update</y>()                                                                                 | Updates the velocity and position based on the acceleration and total force                                    |
| <y>Particle</y>()                                                                                                          | Default constructor. Zeros all values                                                                          |
| <y>Particle</y>(glm::<t>vec3</t> <g>position</g>, glm::<t>vec3</t> <g>velocity</g>, <b>float</b> <g>mass</g>)              | Constructs a particle with provided position, velocity and mass values. If mass is 0, inverse mass is set to 0 |
| <y>~Particle</y>()                                                                                                         | Default destructor                                                                                             |
| <b>virtual</b> glm::<t>vec3</t> <y>GetPointInWorldSpace</y>(glm::<t>vec3</t> <g>point</g>) <b>const</b>                    | Converts the passed point relative to the particle to a point in world space                                   |
| <b>virtual</b> glm::<t>vec3</t> <y>GetPointInLocalSpace</y>(glm::<t>vec3</t> <g>point</g>) <b>const</b>                    | Converts the passed point in world space to a point relative to the particle                                   |
| <b>virtual</b> <b>void</b> <y>AddForceAtPosition</y>(glm::<t>vec3</t> <g>force</g>, glm::<t>vec3</t> <g>position</g>)      | Interface for implementation on rigidbody. Functionally the same as AddForce() on particle                     |
| <b>virtual</b> <b>void</b> <y>AddForceAtLocalPosition</y>(glm::<t>vec3</t> <g>force</g>, glm::<t>vec3</t> <g>position</g>) | Interface for implementation on rigidbody. Functionally the same as AddForce() on particle                     |
| <b>virtual</b> <b>void</b> <y>SetInverseInertiaTensor</y>(glm::<t>dmat3</t> <g>inverseInertiaTensor</g>)                   | Interface for implementation on rigidbody                                                                      |
| <b>virtual</b> <b>void</b> <y>SetInertiaTensor</y>(glm::<t>dmat3</t> <g>inertiaTensor</g>)                                 | Interface for implementation on rigidbody                                                                      |
| <b>virtual</b> <b>void</b> <y>AddTorque</y>(glm::<t>dvec3</t> <g>torque</g>)                                               | Interface for implementation on rigidbody                                                                      |
| <b>virtual</b> <b>void</b> <y>SetAngularVelocity</y>(glm::<t>dvec3</t> <g>angularVelocity</g>)                             | Interface for implementation on rigidbody                                                                      |
| <b>virtual</b> <b>void</b> <y>SetRotation</y>(glm::<t>dvec3</t> <g>rotation</g>)                                           | Interface for implementation on rigidbody                                                                      |
| <b>virtual</b> <b>void</b> <y>SetOrientation</y>(glm::<t>dquat</t> <g>orientation</g>)                                     | Interface for implementation on rigidbody                                                                      |
| <b>virtual</b> glm::<t>dvec3</t> <y>GetAngularVelocity</y>() <b>const</b>                                                  | Interface for implementation on rigidbody                                                                      |
| <b>virtual</b> glm::<t>dquat</t> <y>GetOrientation</y>() <b>const</b>                                                      | Interface for implementation on rigidbody                                                                      |
| <b>virtual</b> glm::<t>dvec3</t> <y>GetRotation</y>() <b>const</b>                                                         | Interface for implementation on rigidbody                                                                      |
| <b>virtual</b> glm::<t>dvec3</t> <y>GetRotationInWorldSpace</y>(glm::<t>dvec3</t> <g>rotation</g>) <b>const</b>            | Interface for implementation on rigidbody                                                                      |
| <b>virtual</b> glm::<t>dvec3</t> <y>GetRotationInLocalSpace</y>(glm::<t>dvec3</t> <g>rotation</g>) <b>const</b>            | Interface for implementation on rigidbody                                                                      |
| <b>virtual</b> glm::<t>dmat3</t> <y>GetInverseInertiaTensor</y>() <b>const</b>                                             | Interface for implementation on rigidbody                                                                      |
| <b>virtual</b> glm::<t>dmat3</t> <y>GetInverseInertiaTensorWorld</y>() <b>const</b>                                        | Interface for implementation on rigidbody                                                                      |
| <b>virtual</b> <b>void</b> <y>Rotate</y>(glm::<t>dvec3</t> <g>rotator</g>)                                                 | Interface for implementation on rigidbody                                                                      |
| <b>virtual</b> <b>void</b> <y>CalculateDerivedData</y>()                                                                   | Interface for implementation on rigidbody                                                                      |

| <b>public <t>Rigidbody</t> class</b> definitions                                                                            | Job                                                                                                            |
| --------------------------------------------------------------------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------------- |
| <b>void</b> <y>AddForceAtPosition</y>(glm::<t>vec3</t> <g>force</g>, glm::<t>vec3</t> <g>position</g>) <b>override</b>      | Affects the rigidbody with a force at the given position                                                       |
| <b>void</b> <y>AddForceAtLocalPosition</y>(glm::<t>vec3</t> <g>force</g>, glm::<t>vec3</t> <g>position</g>) <b>override</b> | Affects the rigidbody with a force at the given local position                                                 |
| glm::<t>vec3</t> <y>GetPointInWorldSpace</y>(glm::<t>vec3</t> <g>point</g>) <b>const</b> <b>override</b>                    | Converts the passed point relative to the particle to a point in world space                                   |
| glm::<t>vec3</t> <y>GetPointInLocalSpace</y>(glm::<t>vec3</t> <g>point</g>) <b>const</b> <b>override</b>                    | Converts the passed point in world space to a point relative to the particle                                   |
| <b>void</b> <y>SetInverseInertiaTensor</y>(glm::<t>dmat3</t> <g>inverseInertiaTensor</g>) <b>override</b>                   | Sets the inverse inertia tensor directly                                                                       |
| <b>void</b> <y>SetInertiaTensor</y>(glm::<t>dmat3</t> <g>inertiaTensor</g>) <b>override</b>                                 | Sets the inverse inertia tensor by supplying an inertia tensor                                                 |
| <b>void</b> <y>AddTorque</y>(glm::<t>dvec3</t> <g>torque</g>) <b>override</b>                                               | Adds torque to the current accumulated torque                                                                  |
| <b>void</b> <y>SetAngularVelocity</y>(glm::<t>dvec3</t> <g>angularVelocity</g>) <b>override</b>                             | Sets the angular velocity                                                                                      |
| <b>void</b> <y>SetRotation</y>(glm::<t>dvec3</t> <g>rotation</g>) <b>override</b>                                           | Sets the orientation by passing a vector rotation                                                              |
| <b>void</b> <y>SetOrientation</y>(glm::<t>dquat</t> <g>orientation</g>) <b>override</b>                                     | Sets the orientation quaternion directly                                                                       |
| glm::<t>dvec3</t> <y>GetAngularVelocity</y>() <b>const</b> <b>override</b>                                                  | Gets the current angular velocity                                                                              |
| glm::<t>dquat</t> <y>GetOrientation</y>() <b>const</b> <b>override</b>                                                      | Gets the current orientation                                                                                   |
| glm::<t>dvec3</t> <y>GetRotation</y>() <b>const</b> <b>override</b>                                                         | Gets the orientation as a rotation vector                                                                      |
| glm::<t>dvec3</t> <y>GetRotationInWorldSpace</y>(glm::<t>dvec3</t> <g>rotation</g>) <b>const</b> <b>override</b>            | Converts a supplied local rotation vector to a world rotation vector                                           |
| glm::<t>dvec3</t> <y>GetRotationInLocalSpace</y>(glm::<t>dvec3</t> <g>rotation</g>) <b>const</b> <b>override</b>            | Converts a supplied world rotation vector to a local rotation vector                                           |
| glm::<t>dmat3</t> <y>GetInverseInertiaTensor</y>() <b>const</b> <b>override</b>                                             | Gets the inverse inertia tensor in local space                                                                 |
| glm::<t>dmat3</t> <y>GetInverseInertiaTensorWorld</y>() <b>const</b> <b>override</b>                                        | Gets the inverse inertia tensor in world space                                                                 |
| <b>void</b> <y>Rotate</y>(glm::<t>dvec3</t> <g>rotator</g>) <b>override</b>                                                 | Rotates the body by a given rotator                                                                            |
| <b>void</b> <y>CalculateDerivedData</y>() <b>override</b>                                                                   | Normalises the orientation, then recalculates the transformation matrix and world inverse inertia tensor       |
| <b>void</b> <y>Update</y>() <b>override</b>                                                                                 | Calls Particle::Update() then updates the angular velocity and orientation, the calls CalculateDerivedData()   |
| <y>Rigidbody</y>()                                                                                                          | Default constructor. Zeros all values                                                                          |
| <y>Rigidbody</y>(glm::<t>vec3</t> <g>position</g>, glm::<t>vec3</t> <g>velocity</g>, <b>float</b> <g>mass</g>)              | Constructs a particle with provided position, velocity and mass values. If mass is 0, inverse mass is set to 0 |

| <b>public <t>ForceGenerator</t> class</b> definitions                                                                         | Job                                                                           |
| ----------------------------------------------------------------------------------------------------------------------------- | ----------------------------------------------------------------------------- |
| <b>virtual</b> <y>~ForceGenerator</y>()                                                                                       | Virtual default destructor, allows implementations to be destructed correctly |
| <b>virtual void</b> <y>UpdateForce</y>(std::<t>weak_ptr</t>\<<t>Particle</t>> <g>particle</g>, <b>float</b> <g>deltaTime</g>) | Updates the forces on the particle                                            |

| <b>public <t>ForceRegistry</t> class</b> definitions                                                                                                  | Job                                                                                                                                       |
| ----------------------------------------------------------------------------------------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------- |
| <b>void</b> <y>Add</y>(std::<t>weak_ptr</t>\<<t>Particle</t>> <g>particle</g>, std::<t>weak_ptr</t>\<std::<t>ForceGenerator</t>> <g>generator</g>)    | Adds a registration with a given particle and generator                                                                                   |
| <b>void</b> <y>Remove</y>(std::<t>weak_ptr</t>\<<t>Particle</t>> <g>particle</g>, std::<t>weak_ptr</t>\<std::<t>ForceGenerator</t>> <g>generator</g>) | Removes a registration with given particle and generator if it exists. Does not remove duplicates. Does not delete particle and generator |
| <b>void</b> <y>Clear</y>()                                                                                                                            | Clears the vector. Does not delete particles and generators                                                                               |
| <b>void</b> <y>UpdateForces</y>(<b>float</b> <g>deltaTime</g>)                                                                                        | Updates the forces for each registration                                                                                                  |

| <b>public <t>DragGen</t> class</b> definitions                                                                                                                                                         | Job                                                    |
| ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ | ------------------------------------------------------ |
| <b>void</b> <y>UpdateForce</y>(std::<t>weak_ptr</t>\<<t>Particle</t>> <g>particle</g>, <b>float</b> <g>deltaTime</g>) <b>override</b>                                                                  | Updates the forces on the particle due to drag         |
| <y>DragGen</y>(<b>float</b> <g>velocityComponent</g>, <b>float</b> <g>velocitySquaredComponent</g>, <b>float</b> <g>angularVelocityComponent</g>, <b>float</b> <g>angularVelocitySquaredComponent</g>) | Constructs a drag force generator with given constants |

| <b>public <t>SpringGen</t> class</b> definitions                                                                                                                                                                                                 | Job                                                                                                                                                     |
| ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ | ------------------------------------------------------------------------------------------------------------------------------------------------------- |
| <b>void</b> <y>UpdateForce</y>(std::<t>weak_ptr</t>\<<t>Particle</t>> <g>particle</g>, <b>float</b> <g>deltaTime</g>) <b>override</b>                                                                                                            | Updates the forces on the particle due to elastic potential                                                                                             |
| <y>SpringGen</y>(<b>float</b> <g>stiffness</g>, <b>float</b> <g>restLength</g>, glm::<t>vec3</t> <g>attachParticle</g>, glm::<t>vec3</t> <g>localAttachPoint</g> = glm::<t>vec3</t>(), glm::<t>vec3</t> <g>attachPoint</g> = glm::<t>vec3</t>()) | Constructs a spring force generator where the spring is attached to another particle. Local attach points can be supplied for rigidbody implementation  |
| <y>SpringGen</y>(<b>float</b> <g>stiffness</g>, <b>float</b> <g>restLength</g>, glm::<t>vec3</t> <g>attachPoint</g>, glm::<t>vec3</t> <g>localAttachPoint</g> = glm::<t>vec3</t>())                                                              | Constructs a spring force generator where the spring is attached to a point in space. A local attach point can be supplied for rigidbody implementation |

| <b>public <t>TorqueGen</t> class</b> definitions                                                                                      | Job                                                                     |
| ------------------------------------------------------------------------------------------------------------------------------------- | ----------------------------------------------------------------------- |
| <b>void</b> <y>UpdateForce</y>(std::<t>weak_ptr</t>\<<t>Particle</t>> <g>particle</g>, <b>float</b> <g>deltaTime</g>) <b>override</b> | Updates the forces on the particle due to drag                          |
| <y>TorqueGen</y>(glm::<t>vec3</t> <g>torque</g>)                                                                                      | Constructs a torque generator to apply a constant torque to a rigidbody |

## Code examples

Particles can be updated through the following process

```
if (m_inverseMass <= 0.f)
{
	return; //0 inv mass is infinite therefore no movement
}

glm::vec3 finalAcceleration = m_acceleration + m_totalForce * m_inverseMass;

m_velocity += finalAcceleration * deltaTime;
m_velocity *= k_damping; //Prevent acceleration due to instability

m_position += m_velocity * deltaTime;

m_totalForce = glm::vec3();
```

Rigidbodies are updated through the following, similar process

```
if (m_inverseMass <= 0.f)
{
	return; //0 inv mass is infinite therefore no movement
}

Particle::Update(deltaTime);

glm::vec3 angularAcceleration = m_worldInverseInertiaTensor * m_totalTorque;

m_angularVelocity += angularAcceleration * deltaTime;

m_angularVelocity *= k_damping;

m_orientation += (deltaTime / 2.) * glm::cross(glm::dquat(0, m_angularVelocity), m_orientation);

CalculateDerivedData();

m_totalTorque = glm::vec3();
```

The ParticleComponent's GetPosition() is an example of how the GetPointInWorldSpace() function can be used. It uses a member variable to hold a vector offset from the transform's position and then uses it with the function to find the position the transform should currently be in based on the particle's poisition and (if a rigidbody), transformation matrix

```
glm::vec3 ParticleComponent::GetPosition() const
{
	return m_particle->GetPointInWorldSpace(-m_offsetFromOrigin);
}
```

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
| 16/04/2026 Version 1.3.2 | Removed Collision class from physics header to fold into Contact in collision header.                                                                                                                                                                                                                                                                 |
| 20/04/2026 Version 1.3.3 | Added Rotate function to more easily rotate rigidbodies. Moved CollisionResolver class over to collision header for more sensible seperation.                                                                                                                                                                                                         |
| 07/05/2026 Version 1.3.4 | Added functions to directly set the inverse inertia tensor. This allows it to be set to a 0 matrix for objects with static rotation (although this can also be achieved by using Particles instead of Rigidbodies).                                                                                                                                   |
| 09/05/2026 Version 1.3.5 | Added function to directly set the orientation with a quaternion. This enables better performance and accuracy than conversion from vectors                                                                                                                                                                                                           |
| 12/05/2026 Version 1.3.6 | Seperater linear and angular components in DragGen. This allows for DragGen to be more customisable.                                                                                                                                                                                                                                                  |

## Reflective Writings

The main physics systems required extensive research to understand how to develop. This research was focused primarily on how 3D physics engines work, with further research into quaternions due to their complexity, and weak and shared pointers for more robust memory management.

Implementing rotation based aspects of the engine such as torque, and updating orientation was the most difficult part of everything covered within the physics.h header file. Usage of the torque and spring generators was vital in testing this behaviour as they allowed visual uderstand of what was happening under specific constraints which made it easier to check what was going on.

## Relevant Sources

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

> Section Owner: Taiga Hookey, h011067n@student.staffs.ac.uk | First Created: 12/03/2026 Last Updated: 12/05/2026.

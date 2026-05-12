<style>
    t { color: #3aebc4ff }
    b { font-weight: inherit; color: #548efaff }
    y { color: #e6ffabff }
    g { color: #b3b3b3ff }
    l { color : #dbf5c4 }
</style>

# <b>namespace</b>: PEngine; <b>class</b>(<b>es</b>): <t>ParticleComponent</t>, <t>RigidbodyComponent</t>, <t>ForceGeneratorComponent</t>, <t>ForceRegistryComponent</t>, <t>CollisionHandlerComponent</t>, <t>ColliderComponent</t>

## Overview

Contains components for the physics

## Types

All types should be in PEngine

| Types                                         | Meaning                                                   |
| --------------------------------------------- | --------------------------------------------------------- |
| _<b>class</b>_ <t>ParticleComponent</t>       | Component which keeps reference to particle class        |
| _<b>class</b>_ <t>RigidbodyComponent</t>       | Component which inherits form ParticleComponent but specifically keeps reference to rigidbody class        |
| _<b>class</b>_ <t>ForceGeneratorComponent</t> | Component which keeps reference to force generator class |
| _<b>class</b>_ <t>ForceRegistryComponent</t>  | Component which keeps reference to force registry class  |
| _<b>class</b>_ <t>CollisionHandlerComponent</t>  | Component which keeps references to a detector, resolver, and associated data  |
| _<b>class</b>_ <t>ColliderComponent</t>  | Component which keeps references to a collider  |

## Functions

| <b>public <t>ParticleComponent</t> class</b> definitions                 | Job                                                    |
| ------------------------------------------------------------------------ | ------------------------------------------------------ |
| <b>void</b> <y>Start</y>() <b>override</b>                               | Creates the particle                                   |
| <b>void</b> <y>Update</y>(<b>float</b> <g>deltaTime</g>) <b>override</b> | Updates the particle                                   |
| <b>void</b> <y>UpdateFromTransform</y>(<b>float</b> <g>deltaTime</g>) | Updates the particle's position and rotation based on the transform                                   |
| <b>void</b> <y>UpdateToTransform</y>() | Updates the transform's position and rotation based on the particle                                   |
| <b>void</b> <y>SetMass</y>(<b>float</b> <g>mass</g>)                     | Calls SetMass(mass) on the particle                    |
| <b>void</b> <y>SetInverseMass</y>(<b>float</b> <g>inverseMass</g>)       | Calls SetInverseMass(inverseMass) on the particle      |
| <b>float</b> <y>GetMass</y>()                                            | Returns the mass from the particle                     |
| <b>float</b> <y>GetInverseMass</y>()                                     | Returns the inverse mass from the particle             |
| <b>void</b> <y>SetAcceleration</y>(glm::<t>vec3</t> <g>acceleration</g>) | Calls SetAcceleration(acceleration) on the particle    |
| <b>void</b> <y>SetVelocity</y>(glm::<t>vec3</t> <g>velocity</g>)         | Calls SetVelocity(velocity) on the particle            |
| <b>void</b> <y>SetPosition</y>(glm::<t>vec3</t> <g>position</g>)         | Calls SetPosition(position) on the particle            |
| <b>void</b> <y>SetOffset</y>(glm::<t>vec3</t> <g>offset</g>)             | Sets the offset for the centre of mass from the origin |
| glm::<t>vec3</t> <y>GetAcceleration</y>() <b>const</b>                                | Returns the acceleration from the particle             |
| glm::<t>vec3</t> <y>GetVelocity</y>() <b>const</b>                                    | Returns the velocity from the particle                 |
| glm::<t>vec3</t> <y>GetPosition</y>() <b>const</b>                                    | Returns the position from the particle                 |
| <b>void</b> <y>AddForce</y>(glm::<t>vec3</t> <g>force</g>)               | Calls AddForce(force) on the particle                  |
| std::<t>weak_ptr</t>\<<t>Particle</t>> <y>GetParticle</y>()              | Returns a weak pointer to the particle                 |

| <b>public <t>RigidbodyComponent</t> class</b> definitions                 | Job                                                    |
| ------------------------------------------------------------------------ | ------------------------------------------------------ |
| <b>void</b> <y>Start</y>() <b>override</b>                               | Creates the rigidbody                                   |
| <b>void</b> <y>SetInertiaTensor</y>(glm::<t>dmat3</t> <g>inertiaTensor</g>) | Calls SetInertiaTensor(inertiaTensor) on the rigidbody    |
| <b>void</b> <y>SetInverseInertiaTensor</y>(glm::<t>dmat3</t> <g>inverseInertiaTensor</g>) | Calls SetInverseInertiaTensor(inverseInertiaTensor) on the rigidbody    |
| <b>void</b> <y>SetSphereInertiaTensor</y>(<b>float</b> <g>radius</g>) | Sets the inertia tensor for a solid sphere based on a standard formula using the current mass and a passed radius    |
| <b>void</b> <y>SetCuboidInertiaTensor</y>(glm::<t>vec3</t> <g>size</g>) | Sets the inertia tensor for a solid cuboid based on a standard formula using the current mass and a passed size    |
| <b>void</b> <y>SetAngularVelocity</y>(glm::<t>vec3</t> <g>velocity</g>) | Calls SetAngularVelocity(velocity) on the rigidbody    |

| <b>public <t>ForceGeneratorComponent</t> class</b> definitions                                                                                                                                                                                                                              | Job                                                                                          |
| ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | -------------------------------------------------------------------------------------------- |
| <b>void</b> <y>SetDragGenerator</y>(<b>float</b> <g>velocityComponent</g>, <b>float</b> <g>velocitySquaredComponent</g>, <b>float</b> <g>angularVelocityComponent</g> = <l>0.f</l>, <b>float</b> <g>angularVelocitySquaredComponent</g> = <l>0.f</l>)                                                                                                                                                                    | Sets the component to hold a drag generator                                                  |
| <b>void</b> <y>SetSpringGenerator</y>(<b>float</b> <g>stiffness</g>, <b>float</b> <g>restLength</g>, std::<t>weak_ptr</t>\<<t>Particle</t>> <g>attachParticle</g>, glm::<t>vec3</t> <g>localAttachPoint</g> = glm::<t>vec3</t>(), glm::<t>vec3</t> <g>attachPoint</g> = glm::<t>vec3</t>()) | Sets the component to hold a spring generator which uses a particle as an attach point       |
| <b>void</b> <y>SetSpringGenerator</y>(<b>float</b> <g>stiffness</g>, <b>float</b> <g>restLength</g>, glm::<t>vec3</t> <g>attachPoint</g>, glm::<t>vec3</t> <g>localAttachPoint</g> = glm::<t>vec3</t>())                                                                                    | Sets the component to hold a spring generator which uses a point in space as an attach point |
| <b>void</b> <y>SetTorqueGenerator</y>(glm::<t>vec3</t> <g>torque</g>)                                                                                                                                                                                                                       | Sets the component to hold a torque generator                                                |
| std::<t>weak_ptr</t>\<<t>Particle</t>> <y>GetGenerator</y>()                                                                                                                                                                                                                                | Returns a weak pointer to the generator                                                      |

| <b>public <t>ForceRegistryComponent</t> class</b> definitions                                                                                    | Job                                                                                                                                  |
| ------------------------------------------------------------------------------------------------------------------------------------------------ | ------------------------------------------------------------------------------------------------------------------------------------ |
| <b>void</b> <y>Add</y>(std::<t>weak_ptr</t>\<<t>Particle</t>> <g>particle</g>, std::<t>weak_ptr</t>\<<t>ForceGenerator</t>> <g>generator</g>)    | Adds a registration with the given particle and generator                                                                            |
| <b>void</b> <y>Remove</y>(std::<t>weak_ptr</t>\<<t>Particle</t>> <g>particle</g>, std::<t>weak_ptr</t>\<<t>ForceGenerator</t>> <g>generator</g>) | Removes a registration with the given particle and generator. Only removes the first copy if multiple of the same registration exist |
| <b>void</b> <y>Clear</y>()                                                                                                                       | Clears the registry                                                                                                                  |
| <b>void</b> <y>Update</y>(<b>float</b> <g>deltaTime</g>) <b>override</b>                                                                         | Updates the forces for all registrations                                                                                             |

| <b>public <t>CollisionHandlerComponent</t> class</b> definitions                 | Job                                                    |
| ------------------------------------------------------------------------ | ------------------------------------------------------ |
| <b>void</b> <y>Start</y>() <b>override</b> | Creates a CollisionHandlerComponent with an associated detector, resolver, and data structure |
| <b>void</b> <y>Update</y>(<b>float</b> <g>deltaTime</g>) <b>override</b> | Runs collision detection, then resolves collisions |
| <b>void</b> <y>AddSphere</y>(std::<t>weak_ptr</t><<t>BoundingSphere</t>> <g>sphere</g>, std::<t>weak_ptr</t><<t>ParticleComponent</t>> <g>particle</g>) | Adds a sphere collider and its associated particle to vectors on the collision handler component |
| <b>void</b> <y>AddAABB</y>(std::<t>weak_ptr</t><<t>AABB</t>> <g>box</g>, std::<t>weak_ptr</t><<t>ParticleComponent</t>> <g>particle</g>) | Adds an AABB collider and its associated particle to vectors on the collision handler component |
| <b>void</b> <y>AddOBB</y>(std::<t>weak_ptr</t><<t>OBB</t>> <g>box</g>, std::<t>weak_ptr</t><<t>ParticleComponent</t>> <g>particle</g>) | Adds an OBB collider and its associated particle to vectors on the collision handler component |
| <b>void</b> <y>AddPlane</y>(std::<t>weak_ptr</t><<t>Plane</t>> <g>plane</g>) | Adds a plane collider to a vector on the collision handler component |

| <b>public <t>ColliderComponent</t> class</b> definitions                 | Job                                                    |
| ------------------------------------------------------------------------ | ------------------------------------------------------ |
| <b>void</b> <y>SetSphereCollider</y>(std::<t>shared_ptr</t><<t>ParticleComponent</t>> <g>body</g>, glm::<t>dmat4</t> <g>offset</g>, <b>float</b> <g>radius</g>, <t>CollisionHandlerComponent</t>\* <g>handler</g>) | Creates a sphere collider for the component and adds it to the handler |
| <b>void</b> <y>AddAABB</y>(std::<t>shared_ptr</t><<t>ParticleComponent</t>> <g>body</g>, glm::<t>vec3</t> <g>offset</g>, glm::<t>vec3</t> <g>halfSize</g>, <t>CollisionHandlerComponent</t>\* <g>handler</g>) | Creates an AABB collider for the component and adds it to the handler |
| <b>void</b> <y>AddOBB</y>(std::<t>shared_ptr</t><<t>ParticleComponent</t>> <g>body</g>, glm::<t>dmat4</t> <g>offset</g>, glm::<t>vec3</t> <g>halfSize</g>, <t>CollisionHandlerComponent</t>\* <g>handler</g>) | Creates an OBB collider for the component and adds it to the handler |
| <b>void</b> <y>AddPlane</y>(<b>float</b> <g>offset</g>, glm::<t>vec3</t> <g>normal</g>, <t>CollisionHandlerComponent</t>\* <g>handler</g>) | Creates a plane collider for the component and adds it to the handlerAdds a plane collider to a vector on the collision handler component |

## Revisions/Updates

All updates, revisions and bug fixes to component go here

| Revision                 | Description % Rationale                                                                                                                                                                                                                                                                                                                                                                                                                                                            |
| ------------------------ | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| 12/03/2026 Version 0.0.0 | Added particle component, enabling the use of the physics system in the scene.                                                                                                                                                                                                                                                                                                                                                                                                     |
| 16/03/2026 Version 0.0.1 | Added force generator component. Changed pointers associated with the force system to share pointers and weak pointer. This allows for simpler memory management in conjunction with the entity-component system, specifically allowing the force generator component to hold any implementation of force generator. When reset, the existing generator will be deleted as neccessary.                                                                                             |
| 16/03/2026 Version 0.1.0 | Added force registry component. Force generators are now usable in the scene.                                                                                                                                                                                                                                                                                                                                                                                                      |
| 23/03/2026 Version 1.0.0 | Updated force generator component to work with rigidbodies for spring generator and add torque generator to available generators. Reworked particle component to work with rigidbodies as well                                                                                                                                                                                                                                                                                     |
| 25/03/2026 Version 1.0.1 | Fixed bugs in getting and setting position and orientation from and to transform for particle component                                                                                                                                                                                                                                                                                                                                                                            |
| 26/03/2026 Version 1.1.0 | Fixed more bugs in getting and setting position and orientation from and to transform for particle component                                                                                                                                                                                                                                                                                                                                                                       |
| 16/04/2026 Version 1.1.1 | Fixed bug caused by using abs() instead of std::abs().                                                                                                                                                                                                                                                                                                                                                                                                                             |
| 20/04/2026 Version 2.0.0 | Added CollisionHandlerComponent to encapsulate a CollisionDetector, CollisionResolver as well as associated CollisionData and colliders. This simplifies use of the collision system when using the engine. Added ColliderComponent to handle colliders for an Entity.                                                                                                                                                                                                             |
| 23/04/2026 Version 2.0.1 | Fixed bugs to get collision system working.                                                                                                                                                                                                                                                                                                                                                                                                                                        |
| 27/04/2026 Version 2.0.2 | Added AABB and OBB to ColliderComponent. Created RigidbodyComponent as child of ParticleComponent to allow default setup of both Particles and Rigidbodys as Components meaning that both can be accessed without changing the engine.                                                                                                                                                                                                                                             |
| 07/05/2026 Version 2.0.3 | Added functions to allow for altering the inertia tensor to the RigidbodyComponent. One allows for general control, the other two allow easy setup for inertia tensors of spheres and cuboid objects. Also changed SetInverseMass to also set the inverse inertia tensor to a 0 matrix if inverse mass is set to 0. Since setting the inverse mass to 0 is the engine's way of setting objects to be static, this ensures that the object is also static with angular integration. |
| 09/05/2026 Version 2.0.4 | Changed update for ParticleComponent to work with reworked Transform. This meant using the Transform's orientation quaternion directly instead of converting it to a vector and back, meaning that higher accuracy and performance should be preserved.                                                                                                                                                                                                                            |
| 11/05/2026 Version 2.0.5 | Added OBB-Sphere and OBB-OBB collision test to CollisionHandlerComponent update loop. |
| 12/05/2026 Version 2.0.6 | Depreciated OBB-OBB collision due to time constraints. Updated DragGeneratorComponent to match DragGen in seperating constants for angular and linear drag. |

## Reflective Writings

The physics components required the least additional research of the physics aspects of the engine as they didn't require much specific physics or maths knowledge. Instead the components mostly work as interfaces for developers to access meaning that the focus was accessibility.

Something that could be improved about the implementation is the collider component setup. Multiple of the colliders use a matrix for their offset which isn't very user friendly due to the complexity of matricies. It would've been better to use vectors for both linear and angular offset as this would've been more intuitive for users.

## Relevant Sources

Explanation of shared and weak pointers used to understand how to use these for more robust memory management:
- https://en.cppreference.com/w/cpp/memory/shared_ptr.html
- https://en.cppreference.com/w/cpp/memory/weak_ptr.html

Used for set inertia tensor functions on rigidbody componenet:
- https://en.wikipedia.org/wiki/List_of_moments_of_inertia

> Section Owner: Taiga Hookey, h011067n@student.staffs.ac.uk | First Created: 29/03/2026 Last Updated: 12/05/2026.

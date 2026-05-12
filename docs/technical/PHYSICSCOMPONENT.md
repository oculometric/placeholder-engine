<style>
    t { color: #3aebc4ff }
    b { font-weight: inherit; color: #548efaff }
    y { color: #e6ffabff }
    g { color: #b3b3b3ff }
</style>

# <b>namespace</b>: PEngine; <b>class</b>(<b>es</b>): <t>ParticleComponent</t>, <t>ForceGeneratorComponent</t>, <t>ForceRegistryComponent</t>

## Overview

Contains components for the physics

## Types

All types should be in PEngine

| Types                                         | Meaning                                                   |
| --------------------------------------------- | --------------------------------------------------------- |
| _<b>class</b>_ <t>ParticleComponent</t>       | Componenet which keeps reference to particle class        |
| _<b>class</b>_ <t>ForceGeneratorComponent</t> | Componenet which keeps reference to force generator class |
| _<b>class</b>_ <t>ForceRegistryComponent</t>  | Componenet which keeps reference to force registry class  |

## Functions

| <b>public <t>ParticleComponent</t> class</b> definitions                 | Job                                                    |
| ------------------------------------------------------------------------ | ------------------------------------------------------ |
| <b>void</b> <y>Start</y>() <b>override</b>                               | Creates the particle                                   |
| <b>void</b> <y>Update</y>(<b>float</b> <g>deltaTime</g>) <b>override</b> | Updates the particle                                   |
| <b>void</b> <y>SetMass</y>(<b>float</b> <g>mass</g>)                     | Calls SetMass(mass) on the particle                    |
| <b>void</b> <y>SetInverseMass</y>(<b>float</b> <g>inverseMass</g>)       | Calls SetInverseMass(inverseMass) on the particle      |
| <b>float</b> <y>GetMass</y>()                                            | Returns the mass from the particle                     |
| <b>float</b> <y>GetInverseMass</y>()                                     | Returns the inverse mass from the particle             |
| <b>void</b> <y>SetAcceleration</y>(glm::<t>vec3</t> <g>acceleration</g>) | Calls SetAcceleration(acceleration) on the particle    |
| <b>void</b> <y>SetVelocity</y>(glm::<t>vec3</t> <g>velocity</g>)         | Calls SetVelocity(velocity) on the particle            |
| <b>void</b> <y>SetPosition</y>(glm::<t>vec3</t> <g>position</g>)         | Calls SetPosition(position) on the particle            |
| <b>void</b> <y>SetOffset</y>(glm::<t>vec3</t> <g>offset</g>)             | Sets the offset for the centre of mass from the origin |
| glm::<t>vec3</t> <y>GetAcceleration</y>()                                | Returns the acceleration from the particle             |
| glm::<t>vec3</t> <y>GetVelocity</y>()                                    | Returns the velocity from the particle                 |
| glm::<t>vec3</t> <y>GetPosition</y>()                                    | Returns the position from the particle                 |
| <b>void</b> <y>AddForce</y>(glm::<t>vec3</t> <g>force</g>)               | Calls AddForce(force) on the particle                  |
| std::<t>weak_ptr</t>\<<t>Particle</t>> <y>GetParticle</y>()              | Returns a weak pointer to the particle                 |

| <b>public <t>ForceGeneratorComponent</t> class</b> definitions                                                                                                                                                                                                                              | Job                                                                                          |
| ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | -------------------------------------------------------------------------------------------- |
| <b>void</b> <y>SetDragGenerator</y>(<b>float</b> <g>velocityComponent</g>, <b>float</b> <g>velocitySquaredComponent</g>)                                                                                                                                                                    | Sets the component to hold a drag generator                                                  |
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
| 11/05/2026 Version 2.0.5 | Added OBB-Sphere collision test to CollisionHandlerComponent update loop.                                                                                                                                                                                                                                                                                                                                                                                                          |

## Relevant Sources

- https://en.cppreference.com/w/cpp/memory/shared_ptr.html
- https://en.cppreference.com/w/cpp/memory/weak_ptr.html
- https://en.wikipedia.org/wiki/List_of_moments_of_inertia

> Section Owner: Taiga Hookey, h011067n@student.staffs.ac.uk | First Created: 29/03/2026 Last Updated: 09/05/2026.

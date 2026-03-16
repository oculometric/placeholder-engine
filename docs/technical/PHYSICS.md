
# namespace: [PEngine]; [ForceRegistration]; class(es): [Particle,ForceGenerator,ForceRegistry,DragGen,SpringGen,Collision]

## Overview

[IsCopyable/Moveable/Not] | [IsSingleton/Static?] | [OtherImportantDetails]

Contains all of the physical behaviour for the engine

## Types
All types should be in PEngine

| Types                       | Meaning                                                                                    |
|-----------------------------|--------------------------------------------------------------------------------------------|
| *struct* ForceRegistration  | Holds pointers to a particle and its associated force generator                            |
| *class* Particle            | A basic, non-rotating physics body                                                         |
| *class* ForceGenerator      | Interface class for generating forces over a period of time                                |
| *class* ForceRegistry       | Contains a list of all force registrations, updates the forces for each given registration |
| *class* DragGen             | A force generator for drag                                                                 |
| *class* SpringGen           | A force generator for springy forces                                                       |
| *class* Collision           | Holds pointers to a particle and its associated force generator                            |

## Functions

| public Particle class definitions | Job |
|-----------------------------------|-----|
| void SetMass(float mass) | Sets the inverse mass by supplying a mass value (1/inverse mass). PASSING 0 WILL CAUSE ISSUES |
| void SetInverseMass(float inverseMass) | Sets the inverse mass directly |
| float GetMass() | Gets the mass. If inverse mass is 0, also returns 0. INCONSISTENT WITH SET MASS |
| float GetInverseMass() | Gets the inverse mass |
| void SetAcceleration(glm::vec3 acceleration) | Sets the acceleration |
| void SetVelocity(glm::vec3 velocity) | Sets the velocity |
| glm::vec3 GetVelocity() | Gets the velocity |
| glm::vec3 GetPosition() | Gets the position |
| void AddForce(glm::vec3 force) | Adds force using the force accumulation model |
| void Update | Updates the velocity and position based on the acceleration and total force |
| Particle() | Default constructor. Zeros all values |
| Particle(glm::vec3 position, glm::vec3 velocity, float mass) | Constructs a particle with provided position, velocity and mass values. If mass is 0, inverse mass is set to 0 |
| ~Particle() | Default destructor |


| public ForceGenerator class definitions | Job |
|-----------------------------------------|-----|
| virtual ~ForceGenerator() | Virtual default destructor, allows implementations to be destructed correctly |
| virtual void UpdateForce(Particle* particle, float deltaTime) | Updates the forces on the particle |

| public ForceRegistry class definitions | Job |
|----------------------------------------|-----|
| void Add(Particle* particle, ForceGenerator* generator) | Adds a registration with a given particle and generator |
| void Remove(Particle* particle, ForceGenerator* generator) | Removes a registration with given particle and generator if it exists. Does not remove duplicates. Does not delete particle and generator |
| void Clear() | Clears the vector. Does not delete particles and generators |
| void UpdateForces(float deltaTime) | Updates the forces for each registration |

| public DragGen class definitions | Job |
|-----------------------------------------|-----|
| void UpdateForce(Particle* particle, float deltaTime) override | Updates the forces on the particle due to drag |
| DragGen(float velocityComponent, float velocitySquaredComponent) | Constructs a drag force generator with given constants | 

| public SpringGen class definitions | Job |
|-----------------------------------------|-----|
| void UpdateForce(Particle* particle, float deltaTime) override | Updates the forces on the particle due to elastic potential |
| SpringGen(float stiffness, float restLength, glm::vec3 attachParticle) | Constructs a spring force generator where the spring is attached to another particle |
| SpringGen(float stiffness, float restLength, glm::vec3 attachPoint) | Constructs a spring force generator where the spring is attached to a point in space |

## Macros

| Macro Name                              | Definition              | Job                     |
|-----------------------------------------|-------------------------|-------------------------|
| EXAMPLE_MACRO (msg)                     |                         |						  |

## Revisions/Updates
All updates, revisions and bug fixes to component go here

| Revision								  | Description % Rationale				              |
|-----------------------------------------|---------------------------------------------------|
| 02/03/2026 Version 1.0.0 | Created physics header and added particle class. |
| 09/03/2026 Version 1.1.0 | Added force generator interface and force registry. This allows for theoretical implementation of forces but no forces are currently usable. |
| 09/03/2026 Version 1.1.1 | Acceleration is now not reset every frame. Instead a temporary acceleration is calculated based on applied forces. This allows a constant gravity or similar acceleration to be directly set which remains constant until explicitly changed elsewhere. |
| 09/03/2026 Version 1.1.2 | Added drag force generator. |
| 09/03/2026 Version 1.1.3 | Added spring force generator. |
| 09/03/2026 Version 1.1.4 | Began adding simple collisions. |

## Relevant Sources
List of sources/materials used

>Section Owner: Taiga Hookey, h011067n@student.staffs.ac.uk | First Created: 12/03/2026 Last Updated: 12/03/2026.
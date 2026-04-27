#include <physics.h>

using namespace PEngine;

TorqueGen::TorqueGen(glm::vec3 torque)
{ m_torque = torque; }

void TorqueGen::UpdateForce(std::weak_ptr<Particle> particle, float deltaTime)
{ particle.lock()->AddTorque(m_torque); }




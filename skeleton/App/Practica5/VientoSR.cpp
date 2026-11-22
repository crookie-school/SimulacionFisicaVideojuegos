#include "VientoSR.h"

VientoSR::VientoSR(Vector3D vel, float k)
{
	_vel = vel;
	_k = k;
}

void VientoSR::updateForce(SolidoRigido* solido)
{
	solido->aplicarFuerza(_k * (_vel - solido->comprobarDinamico()->getLinearVelocity()));
}

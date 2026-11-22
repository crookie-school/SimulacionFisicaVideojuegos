#include "MuelleSR.h"

MuelleSR::MuelleSR(double k, double restingLength, SolidoRigido* other)
{
	_k = k;
	_restingLength = restingLength;
	_other = other;
}

void MuelleSR::updateForce(SolidoRigido* solido)
{
	Vector3D relativePosVector = _other->getPosicion() - solido->getPosicion();
	Vector3D force;

	const float length = relativePosVector.magnitude(); relativePosVector.normalize();
	const float delta_x = length - _restingLength;

	force = relativePosVector * delta_x * _k;

	solido->aplicarFuerza(force);
}

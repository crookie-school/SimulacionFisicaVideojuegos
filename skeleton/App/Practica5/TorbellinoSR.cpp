#include "TorbellinoSR.h"

TorbellinoSR::TorbellinoSR(Vector3D centro, float intensidad)
{
	_centro = centro;
	_intensidad = intensidad;
}

void TorbellinoSR::updateForce(SolidoRigido* solido)
{
	Vector3D pos = solido->getPosicion();

	const Vector3D tornadoForce = {
		-(pos.getZ() - _centro.getZ()),
		50.f - (pos.getY() - _centro.getY()),
		pos.getX() - _centro.getX()
	};

	solido->aplicarFuerza(_intensidad * tornadoForce);
}

#include "ExplosionSR.h"

ExplosionSR::ExplosionSR(const Vector3D& explosionPos, float explosionStrength, float explosionRadius) :
	position(explosionPos),
	explosionStr(explosionStrength),
	explosionRad(explosionRadius)
{
}

void ExplosionSR::applyTo(SolidoRigido* s)
{
	Vector3D d = s->getPosicion() - position;
	const float r = d.magnitude();
	if (r > explosionRad || r < 1e-4f) return;
	s->aplicarFuerza(d.normalized() * (explosionStr / (r * r)));
}

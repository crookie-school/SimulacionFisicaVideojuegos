#pragma once
#include "GeneradorFuerzaSR.h"

// Fuerza proporcional a la velocidad del solido relativa al aire (a mayor diferencia de velocidad, mas empuje).
class VientoSR : public GeneradorFuerzaSR {
public:
	VientoSR(Vector3D vel = Vector3D(20.0f, 0.0f, 0.0f), float k = 0.4);

	void updateForce(SolidoRigido* solido) override;

	inline void setVelocidad(Vector3D v) { _vel = v; }
	inline Vector3D getVelocidad() const { return _vel; }

protected:
	Vector3D _vel;
	float _k;
};

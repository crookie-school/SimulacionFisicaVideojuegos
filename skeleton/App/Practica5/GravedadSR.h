#pragma once
#include "GeneradorFuerzaSR.h"

// Aplica la gravedad "a mano" (F = m*g) a los solidos dinamicos que la tengan registrada. 
class GravedadSR : public GeneradorFuerzaSR {
public:
	GravedadSR(Vector3D g = Vector3D(0.0f, -9.8f, 0.0f));

	void updateForce(SolidoRigido* solido) override;

	inline void setGravedad(Vector3D g) { _g = g; }
	inline Vector3D getGravedad() const { return _g; }

protected:
	Vector3D _g;
};

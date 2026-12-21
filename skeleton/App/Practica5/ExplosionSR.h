#pragma once
#include "GeneradorFuerzaSR.h"

class ExplosionSR :
    public GeneradorFuerzaSR
{
public:
	ExplosionSR(const Vector3D& explosionPos = {0.f, 0.f, 0.f}, float explosionStrength = 500000, float explosionRadius = 50.f);

	void updateForce(SolidoRigido* solido) override { 
		applyTo(solido); 
	}
	
	void applyTo(SolidoRigido* s);

	void setPosition(const Vector3D& pos) { position = pos; }

protected:
	Vector3D position;
	float explosionStr;
	float explosionRad;
};


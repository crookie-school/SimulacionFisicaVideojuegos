#pragma once
#include "GeneradorFuerzaSR.h"
class MuelleSR :
    public GeneradorFuerzaSR
{
public:
	MuelleSR(double k, double restingLength, SolidoRigido* other);

	void updateForce(SolidoRigido* solido) override;


protected:
	double _k, _restingLength;
	SolidoRigido* _other;
};


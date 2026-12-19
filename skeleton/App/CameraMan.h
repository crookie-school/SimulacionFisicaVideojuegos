#pragma once

#include "../Framework/Render/Camera.h"
#include "Vehicle/Car.h"

class CameraMan
{
public:
	CameraMan(Camera* cam, float orbitDistance, float timeToReturnToCar) : cam(cam), orbitDistance(orbitDistance), timeToReturnToCar(timeToReturnToCar){}

	void setTarget(Car* t) { target = t; }
	void setOrbitDistance(float distance) { orbitDistance = distance; }

	void update(float dt);

private:
	float orbitDistance;
	Car* target;
	Camera* cam;
	float timeToReturnToCar;
	float returnToCarTimer = 0.f;
	bool isFollowingCar = true;
};


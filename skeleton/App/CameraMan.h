#pragma once

#include "../Framework/Render/Camera.h"

class CameraMan
{
public:
	CameraMan(Camera* cam, float orbitDistance) : cam(cam), orbitDistance(orbitDistance){}

	void setTarget(const physx::PxVec3& t) { target = t; }
	void setOrbitDistance(float distance) { orbitDistance = distance; }

	void update(float dt);

private:
	float orbitDistance;
	physx::PxVec3 target = { 0.f, 0.f, 0.f };
	Camera* cam;
};


#include "CameraMan.h"
#include "../Framework/Physics.h"
#include "../Framework/Input.h"

void CameraMan::update(float dt)
{
	physx::PxVec3 camDir = cam->getDir();

	if (Input::get().wasWheelJustSpun() != 0)
	{
		orbitDistance = physx::PxMax(0.1f, orbitDistance-(float)Input::get().wasWheelJustSpun());
	}

	if (Input::get().isMouseButtonDown(Input::MOUSE_RIGHT))
	{
		int dx, dy;
		Input::get().getMouseDelta(dx, dy);

		physx::PxVec3 dirPerpend = camDir.cross({ 0, 1, 0 }).getNormalized();

		camDir = (physx::PxQuat(dx * 0.0005f, { 0, 1, 0 }) * physx::PxQuat(dy * 0.0005f, dirPerpend)).rotate(camDir);

		cam->setDir(camDir);
	}

	physx::PxVec3 camNextEye = target - camDir * orbitDistance;

	physx::PxRaycastBuffer hitData;
	Physics::get().raycast(cam->getEye(), { 0, -1, 0 }, 0.1f, hitData);
	if (hitData.hasAnyHits())
	{
		camNextEye.y = std::max(hitData.block.position.y, camNextEye.y);
		cam->setDir((target - camNextEye).getNormalized());
	}

	cam->setEye(camNextEye);
}

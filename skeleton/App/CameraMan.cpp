#include "CameraMan.h"
#include "../Framework/Physics.h"
#include "../Framework/Input.h"

void CameraMan::update(float dt)
{
	if (Input::get().isMouseButtonDown(Input::MOUSE_RIGHT))
		isFollowingCar = false;

	if (isFollowingCar)
	{
		physx::PxVec3 carVel = target->getVelocity();
		physx::PxVec3 carDir = target->getDirection();
		float velInDir = carDir.dot(carVel);
		bool isForward = velInDir >= 0;
		float dis;
		if(isForward)
		{
			dis = physx::PxClamp(velInDir / 2.f, 10.f, 15.f );
		}
		else
		{
			dis = physx::PxClamp(velInDir / 2.f, -8.f, -5.f);
		}
		physx::PxVec3 camOff = PxVec3{ -carDir.x, 0, -carDir.z } *dis + PxVec3(0, 5, 0);


		physx::PxVec3 finalCamPos = target->getPosition() + camOff;
		physx::PxVec3 currentCamPos = cam->getEye();
		physx::PxVec3 step = (finalCamPos - currentCamPos) * (dt/0.5f);

		physx::PxVec3 interpolatedCamPos = currentCamPos + step;

		cam->setCameraPosition(interpolatedCamPos, target->getPosition() - interpolatedCamPos);
	}
	else
	{
		physx::PxVec3 camDir = cam->getDir();

		if (Input::get().wasWheelJustSpun() != 0)
		{
			orbitDistance = physx::PxMax(0.1f, orbitDistance - (float)Input::get().wasWheelJustSpun());
		}

		if (Input::get().isMouseButtonDown(Input::MOUSE_RIGHT))
		{
			int dx, dy;
			Input::get().getMouseDelta(dx, dy);

			physx::PxVec3 dirPerpend = camDir.cross({ 0, 1, 0 }).getNormalized();

			camDir = (physx::PxQuat(dx * 0.0005f, { 0, 1, 0 }) * physx::PxQuat(dy * 0.0005f, dirPerpend)).rotate(camDir);

			cam->setDir(camDir);

			returnToCarTimer = 0.f;
		}

		physx::PxVec3 camNextEye = target->getPosition() - camDir * orbitDistance;

		physx::PxRaycastBuffer hitData;
		Physics::get().raycast(cam->getEye(), { 0, -1, 0 }, 0.1f, hitData);
		if (hitData.hasAnyHits())
		{
			camNextEye.y = std::max(hitData.block.position.y, camNextEye.y);
			cam->setDir((target->getPosition() - camNextEye).getNormalized());
		}

		cam->setEye(camNextEye);

		returnToCarTimer += dt;
		if (returnToCarTimer >= timeToReturnToCar) isFollowingCar = true;
	}
}

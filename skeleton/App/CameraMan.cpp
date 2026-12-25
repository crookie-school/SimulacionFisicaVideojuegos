#include "CameraMan.h"
#include "../Framework/Physics.h"
#include "../Framework/Input.h"

void CameraMan::update(float dt)
{
	// Si detectamos input del usuario, ponemos el modo orbita
	if (Input::get().isMouseButtonDown(Input::MOUSE_RIGHT))
		isFollowingCar = false;
	
	// Modo seguir al vehiculo
	if (isFollowingCar)
	{
		//  calculamos la posicion de la camara en funcion de la velocidad del vehiculo (para dar mas sensacion de velocidad muevo la camara hacia delante o detras en funcion de la velocidad)
		physx::PxVec3 carVel = target->getVelocity();
		physx::PxVec3 carDir = target->getDirection();
		float velInDir = carDir.dot(carVel);
		float dis = physx::PxClamp(velInDir / 2.f, 10.f, 15.f );

		physx::PxVec3 camOff = PxVec3{ -carDir.x, 0, -carDir.z } * dis + PxVec3(0, 5, 0);

		// Interpolamos la posicion actual de la camara con la posicion deseada para que maree menos y se sienta mas fluido
		physx::PxVec3 finalCamPos = target->getPosition() + camOff;
		physx::PxVec3 currentCamPos = cam->getEye();
		physx::PxVec3 step = (finalCamPos - currentCamPos) * (dt/0.5f);

		physx::PxVec3 interpolatedCamPos = currentCamPos + step;

		cam->setCameraPosition(interpolatedCamPos, target->getPosition() - interpolatedCamPos);
	}
	// Modo orbita libre
	else
	{
		physx::PxVec3 camDir = cam->getDir();

		// Si se mueve la rueda del raton hacemos que se orbite mas de cerca al vehiculo
		if (Input::get().wasWheelJustSpun() != 0)
		{
			orbitDistance = physx::PxMax(0.1f, orbitDistance - (float)Input::get().wasWheelJustSpun());
		}

		// Si se usa el click miramos el desplazamiento del raton en este frame y rotamos la camara en la orbita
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

		// Lanzamos un raycast al suelo para que no se pueda orbitar por debajo del suelo
		physx::PxRaycastBuffer hitData;
		Physics::get().raycast(cam->getEye(), { 0, -1, 0 }, 0.1f, hitData);
		if (hitData.hasAnyHits())
		{
			camNextEye.y = std::max(hitData.block.position.y, camNextEye.y);
			cam->setDir((target->getPosition() - camNextEye).getNormalized());
		}

		cam->setEye(camNextEye);

		// Aumentamos el contador para volver a seguir al vehiculo
		returnToCarTimer += dt;
		if (returnToCarTimer >= timeToReturnToCar) isFollowingCar = true;
	}
}

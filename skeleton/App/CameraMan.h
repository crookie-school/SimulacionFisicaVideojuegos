#pragma once

#include "../Framework/Render/Camera.h"
#include "Vehicle/Vehicle.h"

class CameraMan
{
public:
	CameraMan(Camera* cam, float orbitDistance, float timeToReturnToCar) : cam(cam), orbitDistance(orbitDistance), timeToReturnToCar(timeToReturnToCar){}

	void setTarget(Vehicle* t) { target = t; }
	void setOrbitDistance(float distance) { orbitDistance = distance; }

	void update(float dt);

private:
	float orbitDistance; // Distancia de orbita de la camara
	Vehicle* target; // Vehiculo al que sigue la camara
	Camera* cam; // camara
	float timeToReturnToCar; // tiempo a esperar tras mover la camara con el raton para volver a seguir automaticamente el vehiculo
	float returnToCarTimer = 0.f; // temporizador 
	bool isFollowingCar = true; // Estamos siguiendo al vehiculo o estamos en modo orbita libre
};


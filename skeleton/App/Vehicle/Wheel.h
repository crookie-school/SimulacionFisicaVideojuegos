#pragma once

#include "../../Framework/Physics.h"
#include "../../Framework/Render/Renderer.h"
#include "../../Framework/Resources/ModelLibrary.h"
#include "../ParticleSystem.h"
#include "../ParticleGenerator.h"
#include <iostream>
#include <vector>

/*
	Descriptor de la rueda

	- mountPoint: Punto de montaje de la rueda en espacio local respecto del cuerpo. (m)
	- forward: Direccion de rotacion de la rueda.
	- wheelRadius: Radio de la rueda. (m)
	- suspRestLength: Longitud de reposo de la suspension de la rueda. (m)
	- suspStiffness: Rigidez del muelle de la suspension. (N/m)
	- suspDamping: Amortiguamiento de la suspension. (N*s/m)
	- rollResistanceCoeff: Resistencia al rodamiento de la rueda. (N/N) (Newtons de fuerza de resistencia por newtons de peso en la rueda)
	- rollResistanceSpeedCoeff: Resistencia al rodamiento de la rueda en función de la velocidad. (Ns/Nm)
	- tiresFrictionCoeff: Capacidad de producir fuerza del neumatico. (N/N) (Newtons de fuerza de agarre por newtons de peso en la rueda)
	- brakeCoeff: Factor multiplicativo de la fuerza producida por los frenos.
	- meshName: Nombre del mesh que representa la rueda.
	- flipMesh: Invertir el mesh en el eje transversal al renderizar.
*/
struct WheelDesc
{
	physx::PxVec3 mountPoint, forward;
	float wheelRadius,
		suspRestLength,
		suspStiffness,
		suspDamping,
		rollResistanceCoeff,
		rollResistanceSpeedCoeff,
		tiresFrictionCoeff,
		maxBrakeTorque,
		wheelMass;
	std::string meshName;
	bool flipMesh = false;
};

class Wheel
{
public:
	Wheel(PxRigidDynamic* vehicleBody, const WheelDesc& desc);

	void setMountPoint(physx::PxVec3 mount) { mountPoint = mount; }

	void applyTorque(float torque);
	void applyBrake(float brakeAmount); // brakeAmount: 0 - 1

	float getSteer() const { return steer; }
	void setSteer(float degrees) { steer = degrees; }

	void update(float dt);

	void updateSmoke(float dt);

	void updateTireModel(float dt);

	void render();

	void drawGui();

	float getWheelAngularVelocity() const;

	void setFlipMesh(bool flip) { flipMesh = flip; }

	void setWheelRadius(float radius);

private:
	void updateSuspension(float dt);
	physx::PxVec3 getMountPointGlobal() const;
	void applyForceToCarInMountPoint(const physx::PxVec3& localForce);
	float consumeGrip(const float & forceDesired);
	float pacejka(float D, float C, float B, float E, float x);

	/* Variables del modelo fisico: (tecnicamente constantes aunque se puedan cambiar desde la GUI)
		- vehicleBody: Referencia al cuerpo donde se engancha la rueda.
		- mountPoint: Punto de montaje de la rueda en espacio local respecto del cuerpo. (m)
		- forward: Direccion de rotacion de la rueda.
		- wheelRadius: Radio de la rueda. (m)
		- rollResistanceCoeff: Resistencia al rodamiento de la rueda. (N/N) (Newtons de fuerza de resistencia por newtons de peso en la rueda)
		- rollResistanceSpeedCoeff: Resistencia al rodamiento de la rueda en función de la velocidad. (Ns/Nm)
		- tiresFrictionCoeff: Capacidad de producir fuerza del neumatico. (N/N) (Newtons de fuerza de agarre por newtons de peso en la rueda)
		- brakeCoeff: Factor multiplicativo de la fuerza producida por los frenos.
		- suspRestLength: Longitud de reposo de la suspension de la rueda. (m)
		- suspStiffness: Rigidez del muelle de la suspension. (N/m)
		- suspDamping: Amortiguamiento de la suspension. (N*s/m)
		
		Valores que pueden cambiar en cada actualizacion:
		- steer: Desviacion de la direccion en la que mira la rueda. (rad)
		- suspLength: Longitud de la suspension tras la ultima actualizacion. (m)
		- suspPrevCompression: Compresion de la suspension en la actualizacion anterior. (m)
		- isGrounded: Indica si la rueda esta tocando el suelo tras la ultima actualizacion.
		- longitudinalForce: Acumulador de fuerzas longitudinales en la actualizacion actual. (N)
		- wheelGripBudget: Fuerza maxima que el neumatico puede producir en esta actualizacion. (N)
		- wheelLoad: Peso que cae del cuerpo sobre la rueda. (N)
	*/

	physx::PxRigidDynamic* vehicleBody;
	physx::PxVec3 mountPoint;
	physx::PxVec3 forward;
	float wheelRadius;
	float rollResistanceCoeff;
	float rollResistanceSpeedCoeff;
	float tiresFrictionCoeff;

	float maxBrakeTorque;
	float brakeInput = 0.f;

	float suspRestLength;
	float suspStiffness;
	float suspDamping;

	float wheelMass;
	float wheelInertia;
	float wheelRotation = 0.f; // rotacion total acumulada de la rueda (para dibujarla girando)
	float wheelAngVel = 0.f;

	float steer = 0.f;
	float suspLength;
	float suspPrevCompression = 0.f;
	bool isGrounded = false;

	float accDriveTorque = 0.f;
	float wheelGripBudget = 0.f;
	float wheelLoad = 0.f;

	// Gui
	std::vector<float> suspensionLengthSamples; // Historial de longitudes de la suspension (Para dibujar la grafica en la UI)

	// Render
	std::string tireMeshName; // Nombre del modelo de la rueda
	bool flipMesh; // Indica si invertir el modelo transversalmente
	physx::PxVec3 wheelScale; // Escala de la rueda al renderizarla

	// Particulas
	ParticleSystem smokeSys; // Sistema de particulas del humo de la rueda
	ParticleGenerator smokeGen; // Generador de particulas de humo
};


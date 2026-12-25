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
	- maxBrakeTorque: Torque maximo que son capaces de producir las ruedas (N*m)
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
	Wheel(){}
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
	float pacejka(float D, float C, float B, float E, float x);

	physx::PxRigidDynamic* vehicleBody; // Referencia al cuerpo donde se engancha la rueda.
	physx::PxVec3 mountPoint; // Punto de montaje de la rueda en espacio local respecto del cuerpo. (m)
	physx::PxVec3 forward; // Direccion de rotacion de la rueda.
	float wheelRadius; // Radio de la rueda. (m)
	float rollResistanceCoeff; // Resistencia al rodamiento de la rueda. (N/N) (Newtons de fuerza de resistencia por newtons de peso en la rueda)
	float rollResistanceSpeedCoeff; // Resistencia al rodamiento de la rueda en función de la velocidad. (Ns/Nm)
	float tiresFrictionCoeff; // Capacidad de producir fuerza del neumatico. (N/N) (Newtons de fuerza de agarre por newtons de peso en la rueda)

	float maxBrakeTorque; // Torque maximo que es capaz de producir el freno (N*m)
	float brakeInput = 0.f; // Cuanto se esta pisando el pedal de freno

	float suspRestLength; // Longitud de reposo de la suspension de la rueda. (m)
	float suspStiffness; // Rigidez del muelle de la suspension. (N / m)
	float suspDamping; // Amortiguamiento de la suspension. (N*s/m)

	float wheelMass; // Masa de la rueda (kg)
	float wheelInertia; // Inercia de la rueda (kg * m^2)
	float wheelRotation = 0.f; // Rotacion de la rueda (rad)
	float wheelAngVel = 0.f; // Velocidad angular de la rueda (rad/s)

	float steer = 0.f; // Desviacion de la direccion en la que mira la rueda. (rad)
	float suspLength; // Longitud de la suspension tras la ultima actualizacion. (m)
	float suspPrevCompression = 0.f; // Compresion de la suspension en la actualizacion anterior. (m)
	bool isGrounded = false; // Indica si la rueda esta tocando el suelo tras la ultima actualizacion.

	float accDriveTorque = 0.f; // Torque producido por el motor en el frame actual (N*m)
	float finalForceApplied = 0.f; // Fuerza producida por el neumatico en este frame. (N)
	float wheelLoad = 0.f; // Peso que cae del cuerpo sobre la rueda. (N)

	float slipRatio = 0.f;
	float slipAngle = 0.f;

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


#pragma once

#include <vector>
#include <algorithm>
#include <cassert>
#include "../../ImGui/imgui.h"
#include "Wheel.h"

/*
	Descriptor del motor:
	- differentialRatio: ratio del diferencial. (N/N)
	- transmissionEficciency: cantidad de fuerza perdida por la transmision. (N/N)
	- idleRPM: RPM base del motor (cuando no se le inyecta combustible). (RPM)
	- gears: vector con los ratios de cada cambio. (N/N)
	- RPMtoTorqueCurve: vector con los puntos de la grafica del torque.
		- Cada punto es un par <RPM, torque> que dice el torque que puede producir el motor dado un cierto RPM.
		- Cada punto se interpola linealmente.
*/
struct EngineDesc
{
	float differentialRatio;
	float transmissionEfficieny = 0.7f;
	float idleRPM = 1000.f;
	std::vector<float> gears;
	std::vector<std::pair<float, float>> RPMtoTorqueCurve; // pares <RPM, torque>
};

class Engine
{
public:
	Engine(const EngineDesc& desc);

	void attachWheel(Wheel* w) { wheelsAttached.push_back(w); }
	void detachWheel(Wheel* w) { wheelsAttached.erase(std::find(wheelsAttached.begin(), wheelsAttached.end(), w)); }
	bool isWheelAttached(Wheel* w) { return std::find(wheelsAttached.begin(), wheelsAttached.end(), w) != wheelsAttached.end(); }

	void setThrottlePosition(float amount) { throttlePosition = amount; } // 1-0
	float getThrottlePosition() const { return throttlePosition; }

	int getCurrentGear() const { return currentGear; }
	void changeGear(int gear)
	{
		assert(gear >= 0 && gear < gears.size());
		currentGear = gear;
	}

	void update(float dt);

	void drawGui();

private:

	float getTorqueFromRPM(float rpm);

	/*
		Variables del modelo del motor: (constantes)
		- differentialRatio: ratio del diferencial. (N/N)
		- transmissionEficciency: cantidad de fuerza perdida por la transmision. (N/N)
		- idleRPM: RPM base del motor (cuando no se le inyecta combustible). (RPM)
		- gears: vector con los ratios de cada cambio. (N/N)
		- RPMtoTorqueCurve: vector con los puntos de la grafica del torque.
			- Cada punto es un par <RPM, torque> que dice el torque que puede producir el motor dado un cierto RPM.
			- Cada punto se interpola linealmente.
		- wheelsAttached: vector con referencias a las ruedas que reciben torque del motor.

		Variables que pueden cambiar en cada actualizacion:
		- throttlePosition: Posicion del pedal del acelerador (0 - 1)
		- currRPM: RPM actuales del motor (RPM)
		- currentGear: Marcha actual del motor. (indice al vector de cambios)
	*/
	float differentialRatio;
	float transmissionEfficieny;
	float idleRPM;
	std::vector<float> gears;
	std::vector<std::pair<float, float>> RPMtoTorqueCurve;
	std::vector<Wheel*> wheelsAttached;

	float throttlePosition = 0.f;
	float currRPM = 0.f;
	int currentGear = 0;
};


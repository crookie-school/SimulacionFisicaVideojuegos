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
	int getAmountGears() const { return gears.size(); }
	void changeGear(int gear){
		assert(gear >= 0 && gear < gears.size());
		currentGear = gear;
	}
	float getRPM() const { return std::max(std::abs(currRPM), idleRPM); }
	float getMaxRPM() const { return RPMtoTorqueCurve.back().first; }

	void update(float dt);

	void drawGui();

private:

	float getTorqueFromRPM(float rpm);

	float differentialRatio; // ratio del diferencial. (N/N)
	float transmissionEfficieny; // cantidad de fuerza perdida por la transmision. (N/N)
	float idleRPM; // RPM base del motor (cuando no se le inyecta combustible). (RPM)
	std::vector<float> gears; // tabla con los ratios de cada cambio. (N/N)
	std::vector<std::pair<float, float>> RPMtoTorqueCurve; // vector con los puntos de la grafica del torque.
	//																- Cada punto es un par <RPM, torque> que dice el torque que puede producir el motor dado un cierto RPM.
	//																- Cada punto se interpola linealmente.

	std::vector<Wheel*> wheelsAttached; // vector con referencias a las ruedas que reciben torque del motor.

	float throttlePosition = 0.f; // Posicion del pedal del acelerador(0 - 1)
	float currRPM = 0.f; // RPM actuales del motor(RPM)
	int currentGear = 0; // Marcha actual del motor. (indice al vector de cambios)
};


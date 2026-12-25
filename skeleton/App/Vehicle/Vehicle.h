#pragma once

#include "Wheel.h"
#include "Engine.h"
#include "../../Framework/Physics.h"
#include "../../Framework/Render/Renderer.h"
#include "../../ImGui/imgui.h"
#include <vector>
#include "../ForceGenerator.h"

/*
    Descritor del coche:
    - carSize: Tamano del cuerpo fisico del coche (un cubo) (m)
    - mass: Masa del coche (kg)
*/
#define IDLE_WHEEL  0b000 // No recibe torque y no gira
#define DRIVE_WHEEL 0b001 // Recibe torque
#define STEER_WHEEL 0b010 // Recibe giro
#define BRAKE_WHEEL 0b100
struct VehicleDesc
{
    std::vector<WheelDesc> wheels;
    std::vector<uint8_t> wheelFlags;
    EngineDesc engine;
    physx::PxVec3 bodySize;
    physx::PxVec3 inertiaTensor;
    float mass;
    std::string mesh;
    physx::PxVec3 meshOffset = { 0.f, 0.f, 0.f };
};

class Vehicle
{
public:
	Vehicle(const physx::PxVec3& spawnPosition, const VehicleDesc& carDesc);

    void update(float dt);

    void render();

    void drawGui();

    void changeGear(int gear) { engine.changeGear(gear); }

    void setSteer(float rad) { for (Wheel* w : steerWheels) w->setSteer(rad); }
    float getSteer() const { return steerWheels[0]->getSteer(); }

    void setThrottlePos(float amount) { engine.setThrottlePosition(amount); }
    float getThrottlePos() const { return engine.getThrottlePosition(); }

    void brake(float amount) { for (Wheel* w : brakeWheels) w->applyBrake(amount); }
    
    physx::PxVec3 getPosition() { return carBody->getGlobalPose().p; }
    physx::PxVec3 getDirection() { return carBody->getGlobalPose().rotate(physx::PxVec3(0, 0, 1)); }
    physx::PxVec3 getVelocity() { return carBody->getLinearVelocity(); }
    physx::PxRigidDynamic* getBody() { return carBody; }

private:
    std::string carMeshName; // Nombre del mesh a renderizar
	physx::PxRigidDynamic* carBody; // Cuerpo fisico del coche
	std::vector<Wheel> wheels; // Ruedas del coche
	std::vector<Wheel*> steerWheels; // Ruedas del coche usadas para girar
	std::vector<Wheel*> brakeWheels; // Ruedas del coche usadas para girar
    Engine engine; // Motor del coche
    float carFrontArea; // Area del morro del coche (para calcular la resistencia del aire) (m)

    bool drawBodyCollider = false;
    physx::PxVec3 color = { 1.f, 1.f, 1.f};
    physx::PxVec3 scale;
    physx::PxVec3 meshOffset;

    // Particulas
    ParticleSystem sparkSys; // Sistema de particulas de chispas del coche
    ParticleGenerator sparkGen; // Generador de chispas
    GravityForceGenerator sparkGravity;
};


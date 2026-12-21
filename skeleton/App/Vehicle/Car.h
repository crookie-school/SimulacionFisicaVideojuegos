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
struct CarDesc
{
    physx::PxVec3 carSize;
    float mass;
};

class Car
{
public:
	Car(const physx::PxVec3& spawnPosition, const std::string& meshPath, const CarDesc& carDesc, const EngineDesc& engineDesc, const WheelDesc& wheelsDesc);

    void update(float dt);

    void render();

    void drawGui();

    void changeGear(int gear) { engine.changeGear(gear); }

    void setSteer(float rad) { frW.setSteer(rad); flW.setSteer(rad); }
    float getSteer() const { return frW.getSteer(); }

    void setThrottlePos(float amount) { engine.setThrottlePosition(amount); }
    float getThrottlePos() const { return engine.getThrottlePosition(); }

    void brake(float amount) { frW.applyBrake(amount); flW.applyBrake(amount); brW.applyBrake(amount); blW.applyBrake(amount); }
    void pullHandbrake(float amount) { blW.applyBrake(amount); brW.applyBrake(amount); }

    void setSize(const physx::PxVec3& size);
    physx::PxVec3 getPosition() { return carBody->getGlobalPose().p; }
    physx::PxVec3 getDirection() { return carBody->getGlobalPose().rotate(physx::PxVec3(0, 0, 1)); }
    physx::PxVec3 getVelocity() { return carBody->getLinearVelocity(); }
    physx::PxRigidDynamic* getBody() { return carBody; }

private:
    std::string carMeshName; // Nombre del mesh a renderizar
	physx::PxRigidDynamic* carBody; // Cuerpo fisico del coche
	Wheel frW, flW, brW, blW; // Ruedas del coche
    Engine engine; // Motor del coche
    float carFrontArea; // Area del morro del coche (para calcular la resistencia del aire) (m)

    bool drawBodyCollider = true;
    physx::PxVec3 color = { 1.f, 1.f, 1.f};
    physx::PxVec3 scale;

    // Particulas
    ParticleSystem sparkSys; // Sistema de particulas de chispas del coche
    ParticleGenerator sparkGen; // Generador de chispas
    GravityForceGenerator sparkGravity;
};


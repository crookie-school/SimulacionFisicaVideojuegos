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
    - wheels: Vector con la descripcion de cada rueda del vehiculo
    - wheelFlags: tabla que nos dice para cada rueda, que tipo de rueda es con bit flags (se pueden combinar):
                    - IDLE WHEEL: rueda que solo rueda
                    - DRIVE WHEEL: rueda que recibe torque del motor
                    - STEER WHEEL: rueda que se gira al cambiar la direccion
                    - BRAKE WHEEL: rueda que frena al presionar el freno
    - engine: Descripcion del motor del vehiculo
    - bodySize: Tamano del cuerpo fisico del coche (un cubo) (m)
    - inertiaTensor: Diagonal de la matriz del tensor de inercia
    - mass: Masa del coche (kg)
    - mesh: Modelo 3D del vehiculo
    - meshOffset: Posicion del modelo 3D del vehiculo respecto del origen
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
    int getAmountGears() const { return engine.getAmountGears(); }

    void setSteer(float rad) { for (Wheel* w : steerWheels) w->setSteer(rad); }
    float getSteer() const { return steerWheels[0]->getSteer(); }

    void setThrottlePos(float amount) { engine.setThrottlePosition(amount); }
    float getThrottlePos() const { return engine.getThrottlePosition(); }

    void brake(float amount) { for (Wheel* w : brakeWheels) w->applyBrake(amount); }
    
    physx::PxVec3 getPosition() { return body->getGlobalPose().p; }
    physx::PxVec3 getDirection() { return body->getGlobalPose().rotate(physx::PxVec3(0, 0, 1)); }
    physx::PxVec3 getVelocity() { return body->getLinearVelocity(); }
    physx::PxRigidDynamic* getBody() { return body; }

private:
    std::string carMeshName; // Nombre del mesh a renderizar
	physx::PxRigidDynamic* body; // Cuerpo fisico del vehiculo
	std::vector<Wheel> wheels; // Ruedas del vehiculo
	std::vector<Wheel*> steerWheels; // Ruedas del vehiculo usadas para girar
	std::vector<Wheel*> brakeWheels; // Ruedas del vehiculo usadas para frenar
    Engine engine; // Motor del vehiculo
    float carFrontArea; // Area del morro del vehiculo (para calcular la resistencia del aire) (m)

    bool drawBodyCollider = false; // Dibujar o no dibujar el cuerpo fisico del vehiculo
    physx::PxVec3 color = { 1.f, 1.f, 1.f}; // Modificacion del color del modelo 3D
    physx::PxVec3 scale; // Escala del modelo 3D
    physx::PxVec3 meshOffset; // Offset del modelo 3D

    // Particulas
    ParticleSystem sparkSys; // Sistema de particulas de chispas del vehiculo
    ParticleGenerator sparkGen; // Generador de chispas
    GravityForceGenerator sparkGravity; // Gravedad de las chipas
};


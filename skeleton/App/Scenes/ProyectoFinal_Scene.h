#pragma once
#include "../../Framework/Scene/Scene.h"
#include "../../Framework/Render/Renderer.h"
#include "../../Framework/Physics.h"
#include "../../Framework/Input.h"
#include "../../ImGui/imgui.h"
#include <vector>
#include <iostream>

#include "../Vehicle/Car.h"
#include "../Map.h"

class ProyectoFinal_Scene :
    public Scene
{
public:
    using Scene::Scene;

    void init() override
    {
        // suelo
        floorMat = Physics::get().createMaterial(0.2, 0.2, 0.2);
        floor = Physics::get().createStaticRigidbody(physx::PxTransform(physx::PxVec3(0.f, -0.501f, 0.f)));
        physx::PxShape* plane = Physics::get().createShape(physx::PxBoxGeometry(500.f, 0.5f, 500.f), floorMat);
        plane->setFlag(physx::PxShapeFlag::eSCENE_QUERY_SHAPE, true);
        floor->attachShape(*plane);
        plane->release();

        Model& carModel = ModelLibrary::get().addModel("Assets/sedan-sports.obj");
        ModelLibrary::get().addModel("Assets/wheel-default.obj");

        // Vehiculo
        WheelDesc wheelDesc;
        wheelDesc.mountPoint = { 0.5f, -0.3f, 0.7f };
        wheelDesc.forward = { 0.f, 0.f, 1.f };
        wheelDesc.wheelRadius = 0.3f;
        wheelDesc.wheelMass = 15.f;
        wheelDesc.suspRestLength = 0.3f;
        wheelDesc.suspStiffness = 35000;
        wheelDesc.suspDamping = 3000;
        wheelDesc.tiresFrictionCoeff = 0.9f;
        wheelDesc.rollResistanceCoeff = 0.012f;
        wheelDesc.rollResistanceSpeedCoeff = 0.0003f;
        wheelDesc.maxBrakeTorque = 2000;
        wheelDesc.meshName = "Assets/wheel-default.obj";

        EngineDesc engineDesc;
        engineDesc.differentialRatio = 3.42f;
        engineDesc.transmissionEfficieny = 0.7f;
        engineDesc.gears = { -2.9, 2.66, 1.78, 1.3, 1.0, 0.74, 0.5 };
        engineDesc.RPMtoTorqueCurve = { {1000, 310}, {1500, 350}, { 2000, 380 }, {3000, 400}, {4500, 400}, {6000, 370} };
        engineDesc.idleRPM = 1000.f;
        
        CarDesc carDesc;
        carDesc.carSize = { 1.5f, 0.8f, 2.2f };
        carDesc.mass = 1500.f;
        car = new Car({ 0.f, 5.f, 0.f }, "Assets/sedan-sports.obj", carDesc, engineDesc, wheelDesc);
        car->changeGear(1);

        map = new Map(5.f);
    }

    void update(double dt) override
    {
        physx::PxVec3 carVel = car->getVelocity();
        physx::PxVec3 carDir = car->getDirection();
        float velInDir = carDir.dot(carVel) * 10 + 20;
        float dis = physx::PxMin(physx::PxSqrt(physx::PxMax(velInDir, 30.f)), 30.f);
        physx::PxVec3 camOff = PxVec3{ -carDir.x, 0, -carDir.z} *dis + PxVec3(0, 5, 0);
        physx::PxVec3 camPos = car->getPosition() + camOff;
        camera->setCameraPosition(camPos, car->getPosition() - camPos);

        car->update(dt);

        if (Input::get().isKeyDown('i')) car->setThrottlePos(1.f);
        else car->setThrottlePos(0.f);

        if (Input::get().isKeyDown('k')) car->brake(0.5f);

        if (Input::get().isKeyDown('j')) car->setSteer(std::fmin(car->getSteer() + PxPi * dt, PxPi/7));
        else if (Input::get().isKeyDown('l')) car->setSteer(std::fmax(car->getSteer() - PxPi * dt, -PxPi/7));
        else car->setSteer(car->getSteer() * 0.8f * dt);

        static int gear = 1;
        if (Input::get().wasKeyJustPressed('u'))
        {
            gear = std::max(--gear, 0);
            car->changeGear(gear);
        }
        else if(Input::get().wasKeyJustPressed('o'))
        {
            gear = std::min(++gear, 6);
            car->changeGear(gear);
        }

        if (Input::get().isKeyDown(' ')) car->pullHandbrake(1.f);
    }

    void drawGui() override
    {
        ImGui::Begin("Proyecto Final");
        ImGui::Text("Settings for final project");

        car->drawGui();

        ImGui::End();
    }

    void render() override
    {
        Renderer::get().renderActor(floor, false, { 1.f, 1.f, 1.f, 1.f });
        
        car->render();
        map->render();
    }

    void cleanup() override
    {
        delete car;
        delete map;

        Physics::get().restartScene();
    }

private:
    Car* car;

    physx::PxMaterial* floorMat;
    physx::PxRigidStatic* floor;
    Map* map;
};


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
#include "../CameraMan.h"

#include "../WindTunnel.h"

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
        wheelDesc.maxBrakeTorque = 1200;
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

        cameraMan = new CameraMan(camera, 10.f, 2.f);
        camera->setEye({ 10.f, 10.f, 10.f });
        cameraMan->setTarget(car);

        tunnel = new WindTunnel({50.f, 5.f, 0.f}, {300.f, 0.f, 300.f});
    }

    void update(double dt) override
    {
        cameraMan->update(dt);

        car->update(dt);

        tunnel->update(dt);

        if (Input::get().isKeyDown('i')) car->setThrottlePos(physx::PxMin(1.f, car->getThrottlePos() + (float)dt));
        else car->setThrottlePos(physx::PxMax(0.f, car->getThrottlePos() - (float)dt*2));

        if (Input::get().isKeyDown('k')) car->brake(0.7f);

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
        tunnel->render();
    }

    void cleanup() override
    {
        delete car;
        delete map;
        delete cameraMan;
        delete tunnel;

        Physics::get().restartScene();
    }

private:
    Car* car;

    physx::PxMaterial* floorMat;
    physx::PxRigidStatic* floor;
    Map* map;

    CameraMan* cameraMan;

    WindTunnel* tunnel;
};


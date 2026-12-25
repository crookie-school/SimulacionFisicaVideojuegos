#pragma once
#include "../../Framework/Scene/Scene.h"
#include "../../Framework/Render/Renderer.h"
#include "../../Framework/Physics.h"
#include "../../Framework/Input.h"
#include "../../ImGui/imgui.h"
#include <vector>
#include <iostream>

#include "../Vehicle/Vehicle.h"
#include "../CameraMan.h"

#include "../WindTunnel.h"

class ProyectoFinal_Scene :
    public Scene
{
public:
    using Scene::Scene;

    // Crea un coche tipo sedan
    Vehicle* createSedan(const physx::PxVec3& pos)
    {
        Model& carModel = ModelLibrary::get().addModel("Assets/sedan-sports.obj");
        ModelLibrary::get().addModel("Assets/wheel-default.obj");

        // Descripcion del vehiculo
        WheelDesc wheelDescFL;
        wheelDescFL.mountPoint = { 0.5f, -0.3f, 0.65f };
        wheelDescFL.forward = { 0.f, 0.f, 1.f };
        wheelDescFL.wheelRadius = 0.32f;
        wheelDescFL.wheelMass = 20.f;
        wheelDescFL.suspRestLength = 0.3f;
        wheelDescFL.suspStiffness = 35000;
        wheelDescFL.suspDamping = 3000;
        wheelDescFL.tiresFrictionCoeff = 0.9f;
        wheelDescFL.rollResistanceCoeff = 0.012f;
        wheelDescFL.rollResistanceSpeedCoeff = 0.0003f;
        wheelDescFL.maxBrakeTorque = 2000;
        wheelDescFL.meshName = "Assets/wheel-default.obj";
        WheelDesc wheelDescFR = wheelDescFL;
        wheelDescFR.mountPoint.x *= -1;
        wheelDescFR.flipMesh = true;
        WheelDesc wheelDescBL = wheelDescFL;
        wheelDescBL.mountPoint.z = -0.65;
        wheelDescBL.maxBrakeTorque = 1100;
        WheelDesc wheelDescBR = wheelDescBL;
        wheelDescBR.mountPoint.x *= -1;
        wheelDescBR.flipMesh = true;

        EngineDesc engineDesc;
        engineDesc.differentialRatio = 3.7f;
        engineDesc.transmissionEfficieny = 0.9f;
        engineDesc.gears = { -3.4, 3.6, 2.1, 1.45, 1.1, 0.9, 0.75 };
        engineDesc.RPMtoTorqueCurve = { { 1000,180 }, { 2000,230 }, { 3000,240 }, { 4000,250 }, { 5000,235 }, { 6000,215 } };
        engineDesc.idleRPM = 1000.f;

        VehicleDesc vehicleDesc;
        vehicleDesc.bodySize = { 1.5f, 0.8f, 2.2f };
        vehicleDesc.mass = 1500.f;
        vehicleDesc.inertiaTensor = SolidoRigido::calcularInerciaCaja(vehicleDesc.mass, vehicleDesc.bodySize / 2);
        vehicleDesc.wheels = {
            wheelDescFL,
            wheelDescFR,
            wheelDescBL,
            wheelDescBR
        };
        vehicleDesc.wheelFlags = {
            STEER_WHEEL | BRAKE_WHEEL,
            STEER_WHEEL | BRAKE_WHEEL,
            DRIVE_WHEEL | BRAKE_WHEEL,
            DRIVE_WHEEL | BRAKE_WHEEL
        };
        vehicleDesc.mesh = "Assets/sedan-sports.obj";
        vehicleDesc.meshOffset = { 0, -0.7, 0 };
        vehicleDesc.engine = engineDesc;
        Vehicle* sedan = new Vehicle(pos, vehicleDesc);
        sedan->changeGear(1);

        return sedan;
    }
    // Crea un coche de carreras
    Vehicle* createRaceCar(const physx::PxVec3& pos)
    {
        Model& carModel = ModelLibrary::get().addModel("Assets/race.obj");
        ModelLibrary::get().addModel("Assets/wheel-default.obj");

        // Descripcion del coche de carreras
        WheelDesc wheelDescFL;
        wheelDescFL.mountPoint = { 0.5f, -0.1f, 0.65f };
        wheelDescFL.forward = { 0.f, 0.f, 1.f };
        wheelDescFL.wheelRadius = 0.25f;
        wheelDescFL.wheelMass = 16.f;
        wheelDescFL.suspRestLength = 0.1f;
        wheelDescFL.suspStiffness = 35000;
        wheelDescFL.suspDamping = 3000;
        wheelDescFL.tiresFrictionCoeff = 1.6f;
        wheelDescFL.rollResistanceCoeff = 0.015f;
        wheelDescFL.rollResistanceSpeedCoeff = 0.0003f;
        wheelDescFL.maxBrakeTorque = 2000;
        wheelDescFL.meshName = "Assets/wheel-default.obj";
        WheelDesc wheelDescFR = wheelDescFL;
        wheelDescFR.mountPoint.x *= -1;
        wheelDescFR.flipMesh = true;
        WheelDesc wheelDescBL = wheelDescFL;
        wheelDescBL.mountPoint.z = -0.7;
        wheelDescBL.wheelMass = 20.f;
        wheelDescBL.suspStiffness = 35000;
        wheelDescBL.suspDamping = 3000;
        wheelDescBL.tiresFrictionCoeff = 1.7f;
        wheelDescBL.maxBrakeTorque = 1700;
        WheelDesc wheelDescBR = wheelDescBL;
        wheelDescBR.mountPoint.x *= -1;
        wheelDescBR.flipMesh = true;

        EngineDesc engineDesc;
        engineDesc.differentialRatio = 3.f;
        engineDesc.transmissionEfficieny = 0.92f;
        engineDesc.gears = { -2.9, 2.9, 2.2, 1.75, 1.45, 1.22, 1.05 };
        engineDesc.RPMtoTorqueCurve = { {2000,250}, {3500,320}, {5000,380}, {6500,400}, {7500,380}, {8000,350} };
        engineDesc.idleRPM = 1500.f;

        VehicleDesc vehicleDesc;
        vehicleDesc.bodySize = { 0.7f, 0.4f, 2.2f };
        vehicleDesc.mass = 700.f;
        vehicleDesc.inertiaTensor = SolidoRigido::calcularInerciaCaja(vehicleDesc.mass, vehicleDesc.bodySize / 2);
        vehicleDesc.wheels = {
            wheelDescFL,
            wheelDescFR,
            wheelDescBL,
            wheelDescBR
        };
        vehicleDesc.wheelFlags = {
            STEER_WHEEL | BRAKE_WHEEL,
            STEER_WHEEL | BRAKE_WHEEL,
            DRIVE_WHEEL | BRAKE_WHEEL,
            DRIVE_WHEEL | BRAKE_WHEEL
        };
        vehicleDesc.mesh = "Assets/race.obj";
        vehicleDesc.meshOffset = { 0, -0.4, 0 };
        vehicleDesc.engine = engineDesc;
        Vehicle* raceCar = new Vehicle(pos, vehicleDesc);
        raceCar->changeGear(1);

        return raceCar;
    }
    // Crea un tuk tuk
    Vehicle* createThreeWheeler(const physx::PxVec3& pos)
    {
        Model& carModel = ModelLibrary::get().addModel("Assets/Tuktuk.obj");
        ModelLibrary::get().addModel("Assets/wheel-default.obj");

        // Vehiculo
        WheelDesc wheelDescF;
        wheelDescF.mountPoint = { 0, -0.3f, 0.65f };
        wheelDescF.forward = { 0.f, 0.f, 1.3f };
        wheelDescF.wheelRadius = 0.3f;
        wheelDescF.wheelMass = 10.f;
        wheelDescF.suspRestLength = 0.25f;
        wheelDescF.suspStiffness = 20000;
        wheelDescF.suspDamping = 1500;
        wheelDescF.tiresFrictionCoeff = 0.8f;
        wheelDescF.rollResistanceCoeff = 0.015f;
        wheelDescF.rollResistanceSpeedCoeff = 0.0004f;
        wheelDescF.maxBrakeTorque = 200;
        wheelDescF.meshName = "Assets/wheel-default.obj";
        WheelDesc wheelDescBL = wheelDescF;
        wheelDescBL.mountPoint.z = -0.65f;
        wheelDescBL.mountPoint.x = 0.5;
        wheelDescBL.maxBrakeTorque = 250;
        wheelDescBL.suspStiffness = 10000;
        WheelDesc wheelDescBR = wheelDescBL;
        wheelDescBR.mountPoint.x *= -1;
        wheelDescBR.flipMesh = true;

        EngineDesc engineDesc;
        engineDesc.differentialRatio = 5.f;
        engineDesc.transmissionEfficieny = 0.85f;
        engineDesc.gears = { -4.5, 4.5, 2.7, 1.7, 1.15 };
        engineDesc.RPMtoTorqueCurve = { {1500,52}, {2000,55}, {3000,58}, {4000,59}, {5000,57}, {5500,55} };
        engineDesc.idleRPM = 1300.f;

        VehicleDesc vehicleDesc;
        vehicleDesc.bodySize = { 1.5f, 1.f, 2.2f };
        vehicleDesc.mass = 550.f;
        vehicleDesc.inertiaTensor = SolidoRigido::calcularInerciaCaja(vehicleDesc.mass, vehicleDesc.bodySize / 2);
        vehicleDesc.wheels = {
            wheelDescF,
            wheelDescBL,
            wheelDescBR
        };
        vehicleDesc.wheelFlags = {
            STEER_WHEEL | BRAKE_WHEEL,
            DRIVE_WHEEL | BRAKE_WHEEL,
            DRIVE_WHEEL | BRAKE_WHEEL
        };
        vehicleDesc.mesh = "Assets/Tuktuk.obj";
        vehicleDesc.meshOffset = { 0, -0.7, 0 };
        vehicleDesc.engine = engineDesc;
        Vehicle* threeWheeler = new Vehicle(pos, vehicleDesc);
        threeWheeler->changeGear(1);

        return threeWheeler;
    }
    // Crea un tractor
    Vehicle* createTractor(const physx::PxVec3& pos)
    {
        Model& carModel = ModelLibrary::get().addModel("Assets/tractor.obj");
        ModelLibrary::get().addModel("Assets/wheel-tractor-front.obj");
        ModelLibrary::get().addModel("Assets/wheel-tractor-back.obj");

        // Vehiculo
        WheelDesc wheelDescFL;
        wheelDescFL.mountPoint = { 0.5f, -0.3f, 0.8f };
        wheelDescFL.forward = { 0.f, 0.f, 1.f };
        wheelDescFL.wheelRadius = 0.4f;
        wheelDescFL.wheelMass = 100.f;
        wheelDescFL.suspRestLength = 0.35f;
        wheelDescFL.suspStiffness = 120000;
        wheelDescFL.suspDamping = 12000;
        wheelDescFL.tiresFrictionCoeff = 0.8f;
        wheelDescFL.rollResistanceCoeff = 0.012f;
        wheelDescFL.rollResistanceSpeedCoeff = 0.0003f;
        wheelDescFL.maxBrakeTorque = 2000;
        wheelDescFL.meshName = "Assets/wheel-tractor-front.obj";
        WheelDesc wheelDescFR = wheelDescFL;
        wheelDescFR.mountPoint.x *= -1;
        wheelDescFR.flipMesh = true;
        WheelDesc wheelDescBL = wheelDescFL;
        wheelDescBL.meshName = "Assets/wheel-tractor-back.obj";
        wheelDescBL.wheelRadius = 0.6f;
        wheelDescBL.wheelMass = 250.f;
        wheelDescBL.suspStiffness = 300000;
        wheelDescBL.suspDamping = 20000;
        wheelDescBL.suspRestLength = 0.1f;
        wheelDescBL.mountPoint.z = -0.65;
        wheelDescBL.maxBrakeTorque = 6000;
        WheelDesc wheelDescBR = wheelDescBL;
        wheelDescBR.mountPoint.x *= -1;
        wheelDescBR.flipMesh = true;

        EngineDesc engineDesc;
        engineDesc.differentialRatio = 22.f;
        engineDesc.transmissionEfficieny = 0.85f;
        engineDesc.gears = {-7.0, 8.0, 5.0, 3.2, 2.0, 1.3, 0.8};
        engineDesc.RPMtoTorqueCurve = { {1000,420}, {1200,480}, {1400,500}, {1600,490}, {1800,460}, {2200,380} };
        engineDesc.idleRPM = 850.f;

        VehicleDesc vehicleDesc;
        vehicleDesc.bodySize = { 1.5f, 1.2f, 2.2f };
        vehicleDesc.mass = 5000.f;
        vehicleDesc.inertiaTensor = SolidoRigido::calcularInerciaCaja(vehicleDesc.mass, vehicleDesc.bodySize / 2);
        vehicleDesc.wheels = {
            wheelDescFL,
            wheelDescFR,
            wheelDescBL,
            wheelDescBR
        };
        vehicleDesc.wheelFlags = {
            STEER_WHEEL | BRAKE_WHEEL,
            STEER_WHEEL | BRAKE_WHEEL,
            DRIVE_WHEEL | BRAKE_WHEEL,
            DRIVE_WHEEL | BRAKE_WHEEL
        };
        vehicleDesc.mesh = "Assets/tractor.obj";
        vehicleDesc.meshOffset = { 0, -0.7, 0 };
        vehicleDesc.engine = engineDesc;
        Vehicle* tractor = new Vehicle(pos, vehicleDesc);
        tractor->changeGear(1);

        return tractor;
    }

    void init() override
    {
        // Crea los coches disponibles
        vehicles.push_back(createTractor({0, 3, -10}));
        vehicles.push_back(createSedan({0, 3, 0}));
        vehicles.push_back(createThreeWheeler({ 0, 3, 10 }));
        vehicles.push_back(createRaceCar({ 0, 3, 20 }));

        // Obtiene el modelo del mapa
        Model& mapModel = ModelLibrary::get().addModel("Assets/Mapa.obj");
        // Crea el cuerpo del mapa
        physx::PxRigidStatic* body = Physics::get().createStaticRigidbody(physx::PxTransform({0, 0, 0}));
        // Crea una malla de colisiones usando la version simplificada del modelo 3D
        physx::PxShape* collisionShape;
        physx::PxTriangleMeshGeometry triGeom;
        triGeom.triangleMesh = Physics::get().cookMesh(mapModel, "Plane");
        triGeom.scale = physx::PxMeshScale({ 7.f, 7.f, 7.f });
        floorMat = Physics::get().createMaterial(0.2, 0.2, 0.2);
        // Usamos la malla de colisiones para definir las colisiones del mapa
        collisionShape = Physics::get().createShape(triGeom, floorMat);
        collisionShape->setFlag(physx::PxShapeFlag::eSCENE_QUERY_SHAPE, true);
        body->attachShape(*collisionShape);
        collisionShape->release();

        // Creamos el camera manager
        cameraMan = new CameraMan(camera, 10.f, 2.f);
        camera->setEye({ 10.f, 10.f, 10.f });
        cameraMan->setTarget(vehicles[selectedVehicle]);

        // Creamos el sistema de cajas y viento
        tunnel = new WindTunnel({50.f, 5.f, 100.f}, {0.f, 0.f, -300.f});
    }

    void update(double dt) override
    {
        // Actualizamos la camara
        cameraMan->setTarget(vehicles[selectedVehicle]);
        cameraMan->update(dt);

        // Actualizamos los vehiculos
        for (Vehicle* v : vehicles) v->update(dt);

        // Actualizamos las cajas y el viento
        tunnel->update(dt);

        // Aplicamos el input del usuario al coche actual
        Vehicle* car = vehicles[selectedVehicle];
        // Gas (se aumenta y disminuye progresivamente)
        if (Input::get().isKeyDown('i')) car->setThrottlePos(physx::PxMin(1.f, car->getThrottlePos() + (float)dt));
        else car->setThrottlePos(physx::PxMax(0.f, car->getThrottlePos() - (float)dt*2));

        // Freno
        if (Input::get().isKeyDown('k')) car->brake(0.7f);

        // Direccion (Se hace progresivo para que no responda de forma muy brusca
        if (Input::get().isKeyDown('j')) 
            car->setSteer(std::fmin(car->getSteer() + PxPi * dt, PxPi/7));
        else if (Input::get().isKeyDown('l')) car->setSteer(std::fmax(car->getSteer() - PxPi * dt, -PxPi/7));
        else car->setSteer(car->getSteer() * 0.8f * dt);

        // Cambio de marchas
        static int gear = 1;
        if (Input::get().wasKeyJustPressed('u'))
        {
            gear = std::max(--gear, 0);
            car->changeGear(gear);
        }
        else if(Input::get().wasKeyJustPressed('o'))
        {
            gear = std::min(++gear, car->getAmountGears()-1);
            car->changeGear(gear);
        }

        // Cambiamos el vehiculo actual
        if (Input::get().wasKeyJustPressed('p')) selectedVehicle = (selectedVehicle + 1) % vehicles.size();
    }

    void drawGui() override
    {
        ImGui::Begin("Proyecto Final");
        ImGui::Text("Settings for final project");

        vehicles[selectedVehicle]->drawGui();

        ImGui::End();
    }

    void render() override
    {
        Renderer::get().renderMeshModel(ModelLibrary::get().getModel("Assets/Mapa.obj"), "Detailed", physx::PxTransform({0, 0, 0}), { 7.f, 7.f, 7.f });
        
        for (Vehicle* v : vehicles) v->render();
        tunnel->render();
    }

    void cleanup() override
    {
        for (Vehicle* v : vehicles) delete v;
        vehicles.clear();
        delete cameraMan;
        delete tunnel;

        Physics::get().restartScene();
    }

private:
    int selectedVehicle = 0; // indice del vehiculo seleccionado en la tabla de vehiculos
    std::vector<Vehicle*> vehicles; // vehiculos de la escena

    physx::PxMaterial* floorMat; // material del suelo de la escena

    CameraMan* cameraMan; // camara

    WindTunnel* tunnel; // cajas y viento
};


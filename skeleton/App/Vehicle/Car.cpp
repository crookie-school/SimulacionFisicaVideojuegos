#include "Car.h"
#include "../../Framework/Resources/ModelLibrary.h"

Car::Car(const physx::PxVec3& spawnPosition, const std::string& meshPath, const CarDesc& carDesc, const EngineDesc& engineDesc, const WheelDesc& wheelsDesc) :
    carBody(Physics::get().createDynamicRigidbody(physx::PxTransform(spawnPosition))),
    engine(engineDesc),
    frW(carBody, wheelsDesc),
    flW(carBody, wheelsDesc),
    brW(carBody, wheelsDesc),
    blW(carBody, wheelsDesc),
    carFrontArea(carDesc.carSize.x* carDesc.carSize.y),
    carMeshName(meshPath),
    sparkGen(0, ParticleGenerationConfig{
            1.f, 0.f,
            {0, 0, 0}, {0.5, 0.5, 0.5},
            GeneratorShape::Sphere, GeneratorVelType::Radial,
            {0, 0, 0}, {0, 0, 0}, 5, 1,
            1.f, 0.5f,
            0.4f, 0.f,
            {1.f, 1.f, 0.f, 1.f}, {0.1f, 0.1f, 0.1f, 0.f},
            0.02f, 0.005f
        }),
    sparkGravity({0.f, -9.8f, 0.f})
{
    // Montamos las ruedas en el sitio (En este caso el coche sobrescribe la montura que traen y usa la de una para montar todas de forma simetrica
    frW.setMountPoint({ -wheelsDesc.mountPoint.x, wheelsDesc.mountPoint.y, wheelsDesc.mountPoint.z }); 
    flW.setMountPoint({ wheelsDesc.mountPoint.x, wheelsDesc.mountPoint.y, wheelsDesc.mountPoint.z }); frW.setFlipMesh(true);
    brW.setMountPoint({ -wheelsDesc.mountPoint.x, wheelsDesc.mountPoint.y, -wheelsDesc.mountPoint.z });
    blW.setMountPoint({ wheelsDesc.mountPoint.x, wheelsDesc.mountPoint.y, -wheelsDesc.mountPoint.z }); brW.setFlipMesh(true);

    // Enganchamos las ruedas de atras al motor (simulando un coche rear wheel drive)
    engine.attachWheel(&brW);
    engine.attachWheel(&blW);

    // Creamos el cuerpo fisico del coche
    physx::PxMaterial* carMat = Physics::get().createMaterial(0.5, 0.5, 0.5);
    physx::PxShape* cube = Physics::get().createShape(physx::PxBoxGeometry(carDesc.carSize / 2.f), carMat);
    cube->setFlag(physx::PxShapeFlag::eSCENE_QUERY_SHAPE, false);
    carBody->attachShape(*cube);
    cube->release();

    physx::PxRigidBodyExt::setMassAndUpdateInertia(*carBody, carDesc.mass);

    Physics::get().addActorCollisionListener(carBody, [this](physx::PxActor* other, physx::PxVec3 point)
        {
            sparkGen.setPosition(point);
            sparkGen.generate(sparkSys, 20);
        });
}

void Car::update(float dt)
{
    // Calculamos la resistencia con el aire
    const physx::PxVec3 carVel = carBody->getLinearVelocity();
    const float airRestistance = 0.5 * 0.3f * carFrontArea * 1.29f;
    carBody->addForce(-airRestistance * carVel * carVel.magnitude());

    // Actualizamos el motor
    engine.update(dt);

    // Actualizamos cada rueda
    frW.update(dt);
    flW.update(dt);
    brW.update(dt);
    blW.update(dt);

    for (Particle* p : sparkSys)
        sparkGravity.updateForce(p, dt);

    sparkSys.update(dt);
}

void Car::render()
{
    if(drawBodyCollider) Renderer::get().renderActor(carBody, true, {color.x, color.y, color.z, 0.1f});
    frW.render();
    flW.render();
    brW.render();
    blW.render();
    
    Renderer::get().renderMeshModel(ModelLibrary::get().getModel(carMeshName), "body", carBody->getGlobalPose() * physx::PxTransform(0, -0.7f, 0), { 1.f, 1.f, 1.f }, { color.x, color.y, color.z, 1.f});

    for (Particle* p : sparkSys)
        p->render();
}

void Car::drawGui()
{
    ImGui::BeginGroup();
    ImGui::PushID(this);

    ImGui::ColorEdit3("Car body color", &color.x);
    ImGui::Checkbox("Draw body collider", &drawBodyCollider);

    if (ImGui::Button("Reset car pos"))
    {
        carBody->setGlobalPose(physx::PxTransform(physx::PxVec3(0.f, 5.f, 0.f)));
        carBody->setLinearVelocity({ 0.f, 0.f, 0.f });
        carBody->setAngularVelocity({ 0.f, 0.f, 0.f });
    }

    float mass = carBody->getMass();
    if (ImGui::SliderFloat("Mass", &mass, 200.f, 10000))
    {
        physx::PxVec3 size = carBody->getWorldBounds().getDimensions();
        physx::PxRigidBodyExt::setMassAndUpdateInertia(*carBody, mass);
    }

    float throttle = engine.getThrottlePosition();
    if (ImGui::VSliderFloat("##throttle", { 80, 150 }, &throttle, 0, 1, "%.2f\nThrottle"))
        engine.setThrottlePosition(throttle);
    ImGui::SameLine();

    static float brakes;
    if (ImGui::VSliderFloat("##brake", { 80, 150 }, &brakes, 0, 1, "%.2f\nBrake"))
    {
        frW.applyBrake(brakes);
        flW.applyBrake(brakes);
        brW.applyBrake(brakes);
        blW.applyBrake(brakes);
    }
    ImGui::SameLine();

    int gear = engine.getCurrentGear();
    if (ImGui::VSliderInt("##gears", { 80, 150 }, &gear, 0, 6, "%d\nGear"))
        engine.changeGear(gear);

    float steering = frW.getSteer();
    if (ImGui::SliderFloat("Steering", &steering, -physx::PxPi / 4, physx::PxPi / 4))
    {
        frW.setSteer(steering);
        flW.setSteer(steering);
    }
        
    ImGui::Begin("Car info");
    float linVel = carBody->getLinearVelocity().magnitude() * 3.6f;
    float angVel = carBody->getAngularVelocity().magnitude();
    static std::vector<float> linVelocitySamples;
    static std::vector<float> angVelocitySamples;
    static double refresh_time = 0.0;
    while (refresh_time < ImGui::GetTime()) // Create data at fixed 60 Hz rate for the demo
    {
        linVelocitySamples.push_back(linVel);
        if (linVelocitySamples.size() > 50) linVelocitySamples.erase(linVelocitySamples.begin());
        angVelocitySamples.push_back(angVel);
        if (angVelocitySamples.size() > 50) angVelocitySamples.erase(angVelocitySamples.begin());
        refresh_time += 0.5f;
    }

    char overlay[64];
    sprintf(overlay, "linear velocity %f (km/h)", linVel);
    ImGui::PlotLines("##0",
        linVelocitySamples.data(),
        linVelocitySamples.size(),
        0, overlay, 0.f, 200.f, { 500.f, 100.f });

    sprintf(overlay, "angular velocity %f (rad/s)", angVel);
    ImGui::PlotLines("##1",
        angVelocitySamples.data(),
        angVelocitySamples.size(),
        0, overlay, 0.f, 50.f, { 500.f, 100.f });


    ImGui::SeparatorText("Wheel data");
    flW.drawGui();
    frW.drawGui();
    blW.drawGui();
    brW.drawGui();

    ImGui::SeparatorText("Engine data");
    engine.drawGui();
    
    ImGui::End();

    ImGui::PopID();
    ImGui::EndGroup();
}

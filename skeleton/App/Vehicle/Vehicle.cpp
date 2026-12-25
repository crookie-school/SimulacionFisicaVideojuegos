#include "Vehicle.h"
#include "../../Framework/Resources/ModelLibrary.h"

Vehicle::Vehicle(const physx::PxVec3& spawnPosition, const VehicleDesc& carDesc) :
    carBody(Physics::get().createDynamicRigidbody(physx::PxTransform(spawnPosition))),
    engine(carDesc.engine),
    carFrontArea(carDesc.bodySize.x* carDesc.bodySize.y),
    carMeshName(carDesc.mesh),
    meshOffset(carDesc.meshOffset),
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
    // Montamos las ruedas
    wheels.resize(carDesc.wheels.size());
    for (int i = 0; i < carDesc.wheels.size(); ++i)
    {
        wheels[i] = Wheel(carBody, carDesc.wheels[i]);
        if (carDesc.wheelFlags[i] & DRIVE_WHEEL) engine.attachWheel(&wheels[i]);
        if (carDesc.wheelFlags[i] & STEER_WHEEL) steerWheels.push_back(&wheels[i]);
        if (carDesc.wheelFlags[i] & BRAKE_WHEEL) brakeWheels.push_back(&wheels[i]);
    }

    // Creamos el cuerpo fisico del coche
    physx::PxMaterial* carMat = Physics::get().createMaterial(0.5, 0.5, 0.5);
    physx::PxShape* cube = Physics::get().createShape(physx::PxBoxGeometry(carDesc.bodySize / 2.f), carMat);
    cube->setFlag(physx::PxShapeFlag::eSCENE_QUERY_SHAPE, false);
    carBody->attachShape(*cube);
    cube->release();

    carBody->setMass(carDesc.mass);
    carBody->setMassSpaceInertiaTensor(carDesc.inertiaTensor);

    Physics::get().addActorCollisionListener(carBody, [this](physx::PxActor* other, physx::PxVec3 point)
        {
            sparkGen.setPosition(point);
            sparkGen.generate(sparkSys, 30);
        });
}

void Vehicle::update(float dt)
{
    // Calculamos la resistencia con el aire
    const physx::PxVec3 carVel = carBody->getLinearVelocity();
    const float airRestistance = 0.5 * 0.3f * carFrontArea * 1.29f;
    carBody->addForce(-airRestistance * carVel * carVel.magnitude());

    // Actualizamos el motor
    engine.update(dt);

    // Actualizamos cada rueda
    for (Wheel& w : wheels) w.update(dt);

    for (Particle* p : sparkSys)
        sparkGravity.updateForce(p, dt);

    sparkSys.update(dt);
}

void Vehicle::render()
{
    if(drawBodyCollider) Renderer::get().renderActor(carBody, false, {color.x, color.y, color.z, 0.1f});

    for (Wheel& w : wheels) w.render();
    
    Renderer::get().renderMeshModel(ModelLibrary::get().getModel(carMeshName), "body", carBody->getGlobalPose() * PxTransform(meshOffset), { 1.f, 1.f, 1.f }, { color.x, color.y, color.z, 1.f});

    for (Particle* p : sparkSys)
        p->render();
}

void Vehicle::drawGui()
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
        for (Wheel* w : brakeWheels) w->applyBrake(brakes);
    }
    ImGui::SameLine();

    int gear = engine.getCurrentGear();
    if (ImGui::VSliderInt("##gears", { 80, 150 }, &gear, 0, 6, "%d\nGear"))
        engine.changeGear(gear);

    float steering = steerWheels[0]->getSteer();
    if (ImGui::SliderFloat("Steering", &steering, -physx::PxPi / 4, physx::PxPi / 4))
    {
        for (Wheel* w : steerWheels) w->setSteer(steering);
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
    for (Wheel& w : wheels) w.drawGui();

    ImGui::SeparatorText("Engine data");
    engine.drawGui();
    
    ImGui::End();

    ImGui::PopID();
    ImGui::EndGroup();
}

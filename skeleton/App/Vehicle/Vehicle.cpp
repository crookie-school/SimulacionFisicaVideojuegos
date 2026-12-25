#include "Vehicle.h"
#include "../../Framework/Resources/ModelLibrary.h"

Vehicle::Vehicle(const physx::PxVec3& spawnPosition, const VehicleDesc& vehicleDesc) :
    body(Physics::get().createDynamicRigidbody(physx::PxTransform(spawnPosition))),
    engine(vehicleDesc.engine),
    carFrontArea(vehicleDesc.bodySize.x* vehicleDesc.bodySize.y),
    carMeshName(vehicleDesc.mesh),
    meshOffset(vehicleDesc.meshOffset),
    sparkGen(0, ParticleGenerationConfig{
            0.1f, 0.05f,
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
    wheels.resize(vehicleDesc.wheels.size());
    for (int i = 0; i < vehicleDesc.wheels.size(); ++i)
    {
        wheels[i] = Wheel(body, vehicleDesc.wheels[i]);
        if (vehicleDesc.wheelFlags[i] & DRIVE_WHEEL) engine.attachWheel(&wheels[i]);
        if (vehicleDesc.wheelFlags[i] & STEER_WHEEL) steerWheels.push_back(&wheels[i]);
        if (vehicleDesc.wheelFlags[i] & BRAKE_WHEEL) brakeWheels.push_back(&wheels[i]);
    }

    // Creamos el cuerpo fisico del coche
    physx::PxMaterial* carMat = Physics::get().createMaterial(0.5, 0.5, 0.5);
    physx::PxShape* cube = Physics::get().createShape(physx::PxBoxGeometry(vehicleDesc.bodySize / 2.f), carMat);
    cube->setFlag(physx::PxShapeFlag::eSCENE_QUERY_SHAPE, false);
    body->attachShape(*cube);
    cube->release();

    body->setMass(vehicleDesc.mass);
    body->setMassSpaceInertiaTensor(vehicleDesc.inertiaTensor);

    // Escuchamos las colisiones del cuerpo del vehiculo para producir chispas
    Physics::get().addActorCollisionListener(body, [this](physx::PxActor* other, physx::PxVec3 point)
        {
            sparkGen.setPosition(point);
            sparkGen.generate(sparkSys, 30);
        });
}

void Vehicle::update(float dt)
{
    // Calculamos la resistencia con el aire
    const physx::PxVec3 carVel = body->getLinearVelocity();
    const float airRestistance = 0.5 * 0.3f * carFrontArea * 1.29f;
    body->addForce(-airRestistance * carVel * carVel.magnitude());

    // Actualizamos el motor
    engine.update(dt);

    // Actualizamos cada rueda
    for (Wheel& w : wheels) w.update(dt);

    // Actualizamos las chispas
    for (Particle* p : sparkSys)
        sparkGravity.updateForce(p, dt);
    sparkSys.update(dt);
}

void Vehicle::render()
{
    if(drawBodyCollider) Renderer::get().renderActor(body, false, {color.x, color.y, color.z, 0.1f});

    for (Wheel& w : wheels) w.render();
    
    Renderer::get().renderMeshModel(ModelLibrary::get().getModel(carMeshName), "body", body->getGlobalPose() * PxTransform(meshOffset), { 1.f, 1.f, 1.f }, { color.x, color.y, color.z, 1.f});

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
        body->setGlobalPose(physx::PxTransform(physx::PxVec3(0.f, 5.f, 0.f)));
        body->setLinearVelocity({ 0.f, 0.f, 0.f });
        body->setAngularVelocity({ 0.f, 0.f, 0.f });
    }

    float mass = body->getMass();
    if (ImGui::SliderFloat("Mass", &mass, 200.f, 10000))
    {
        physx::PxVec3 size = body->getWorldBounds().getDimensions();
        physx::PxRigidBodyExt::setMassAndUpdateInertia(*body, mass);
    }

    //float throttle = engine.getThrottlePosition();
    //if (ImGui::VSliderFloat("##throttle", { 80, 150 }, &throttle, 0, 1, "%.2f\nThrottle"))
    //    engine.setThrottlePosition(throttle);
    //ImGui::SameLine();

    //static float brakes;
    //if (ImGui::VSliderFloat("##brake", { 80, 150 }, &brakes, 0, 1, "%.2f\nBrake"))
    //{
    //    for (Wheel* w : brakeWheels) w->applyBrake(brakes);
    //}
    //ImGui::SameLine();

    //int gear = engine.getCurrentGear();
    //if (ImGui::VSliderInt("##gears", { 80, 150 }, &gear, 0, engine.getAmountGears()-1, "%d\nGear"))
    //    engine.changeGear(gear);

    //float steering = steerWheels[0]->getSteer();
    //if (ImGui::SliderFloat("Steering", &steering, -physx::PxPi / 4, physx::PxPi / 4))
    //{
    //    for (Wheel* w : steerWheels) w->setSteer(steering);
    //}
        
    ImGui::Begin("Car info");
    float linVel = body->getLinearVelocity().magnitude() * 3.6f;
    float angVel = body->getAngularVelocity().magnitude();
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

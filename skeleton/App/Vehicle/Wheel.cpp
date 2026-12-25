#include "Wheel.h"
#include "../../ImGui/imgui.h"
#include <vector>

Wheel::Wheel(PxRigidDynamic* vehicleBody, const WheelDesc& desc) :
	vehicleBody(vehicleBody),
	mountPoint(desc.mountPoint),
	forward(desc.forward.getNormalized()),
	rollResistanceCoeff(desc.rollResistanceCoeff),
	rollResistanceSpeedCoeff(desc.rollResistanceSpeedCoeff),
	tiresFrictionCoeff(desc.tiresFrictionCoeff),
	suspRestLength(desc.suspRestLength),
	suspStiffness(desc.suspStiffness),
	suspDamping(desc.suspDamping),
	maxBrakeTorque(desc.maxBrakeTorque),
	suspLength(desc.suspRestLength),
	tireMeshName(desc.meshName),
	flipMesh(desc.flipMesh),
	wheelMass(desc.wheelMass),
	wheelInertia(0.5f * desc.wheelMass * desc.wheelRadius * desc.wheelRadius),
	smokeGen(0, ParticleGenerationConfig{
			0.2f, 0.1f,
			{0, 0, 0}, {1, 0, 1},
			GeneratorShape::Point, GeneratorVelType::Independent,
			{0, 1, 0}, {0.5, 0.5, 0.5}, 0, 0,
			2.f, 0.5f,
			0.7f, 0.f,
			{1.f, 1.f, 1.f, 1.f}, {0.1f, 0.1f, 0.15f, 0.f},
			0.05f, 0.2f
		})
{
	setWheelRadius(desc.wheelRadius);
}

// Aplica un torque a la rueda
void Wheel::applyTorque(float torque){
	accDriveTorque += torque;
}

// Aplica una fuerza de frenado
void Wheel::applyBrake(float brakeAmount)
{
	brakeInput = brakeAmount;
}

void Wheel::update(float dt)
{
	updateSuspension(dt);

	updateTireModel(dt);

	updateSmoke(dt);
}

void Wheel::updateSmoke(float dt)
{
	const physx::PxVec3 origin = getMountPointGlobal();

	// Actualizamos el sistema de humo
	smokeSys.update(dt);

	// Comprobamos si se cumplen las condiciones para producir mas humo
	if (isGrounded && 
		(physx::PxAbs(slipAngle) > 0.7f || 
		 slipRatio <= -1.0f ||
		 slipRatio > 2.f
			)) {
		smokeGen.setPosition(origin);
		smokeGen.generate(smokeSys, 1);
	}
}

void Wheel::updateTireModel(float dt)
{
	const physx::PxVec3 origin = getMountPointGlobal();
	const physx::PxTransform pose = vehicleBody->getGlobalPose();

	// Obtenemos las velocidades en los ejes de la rueda
	const physx::PxVec3 wheelFwdDir = pose.rotate(physx::PxQuat(steer, { 0, 1, 0 }).rotate(forward)); // Cogemos la direccion en coordenadas globales de la rueda
	const physx::PxVec3 wheelSideDir = pose.rotate({ 0.f, 1.f, 0.f }).cross(wheelFwdDir); // Cogemos el vector perpendicular de la direccion de la rueda, tambien en global
	const physx::PxVec3 linearVelocityAtWheel = physx::PxRigidBodyExt::getVelocityAtPos(*vehicleBody, origin); // Cogemos la velocidad actual del cuerpo en la posicion de la rueda
	const float fwdLinearSpeed = linearVelocityAtWheel.dot(wheelFwdDir);
	const float sideLinearSpeed = linearVelocityAtWheel.dot(wheelSideDir);

	// Calculamos el deslizamiento de la rueda respecto del suelo
	const float refSpeed = physx::PxMax(PxAbs(fwdLinearSpeed), 1.f);
	slipRatio = (wheelAngVel * wheelRadius - fwdLinearSpeed) / refSpeed;
	slipAngle = physx::PxAtan2(sideLinearSpeed, refSpeed);

	// Parametros de la formula de Pacejka, pueden cambiar en funcion de alguna variable para mas realismo
	const float D = tiresFrictionCoeff * wheelLoad; // Fuerza maxima que pueden producir los neumaticos
	const float B = 3.f;
	const float C = 1.4f;
	const float E = -0.2f;

	// Calculamos las fuerzas laterales del neumatico
	const float sideStrength = -pacejka(D, C, B, E, slipAngle);

	// Integramos la velocidad de rotacion de la rueda, hago subpasos para evitar errores al hacer una integracion explicita
	constexpr float steps = 10;
	float longitudinalStrength = 0.f;
	float nextWheelAngVel = wheelAngVel;
	const float brakeStep = (maxBrakeTorque * brakeInput) * (dt/steps) / wheelInertia;
	for (int i = 0; i < steps; ++i)
	{
		// Calculamos la fuerza longitudinal producida en la rueda en este subpaso
		float stepSlipRatio = (nextWheelAngVel * wheelRadius - fwdLinearSpeed) / refSpeed;
		if (physx::PxAbs(stepSlipRatio) < 0.08f) stepSlipRatio = 0;
		const float stepForce = pacejka(D, C, B, E, stepSlipRatio);

		// Integramos la velocidad angular con el torque del motor y la fuerza del neumatico
		nextWheelAngVel += (dt / steps) * (accDriveTorque - stepForce * wheelRadius) / wheelInertia;

		// Reducimos la velocidad angular con la fuerza de frenado
		nextWheelAngVel = PxAbs(nextWheelAngVel) <= brakeStep ? 0.f : nextWheelAngVel - PxSign(nextWheelAngVel) * brakeStep;

		longitudinalStrength += stepForce;
	}
	longitudinalStrength /= steps;

	// Integramos la rotacion de la rueda
	wheelAngVel = nextWheelAngVel;
	wheelRotation += wheelAngVel * dt;
	wheelRotation = std::fmod(wheelRotation, physx::PxTwoPi);

	// Calculamos la resistencia al rodamiento (resistencia al movimiento de frente)
	const float crr = rollResistanceCoeff + rollResistanceSpeedCoeff * fwdLinearSpeed;
	const float rollResStrength = -crr * wheelLoad * physx::PxClamp(fwdLinearSpeed, -1.f, 1.f);

	// Aplicamos las fuerzas
	physx::PxVec3 totalForce = wheelFwdDir * (longitudinalStrength + rollResStrength) + wheelSideDir * sideStrength;
	finalForceApplied = totalForce.magnitude();

	// Clampeamos la fuerza para que no pueda exceder el limite de agarre
	if (finalForceApplied > tiresFrictionCoeff * wheelLoad)
		totalForce = totalForce.getNormalized() * D;

	physx::PxRigidBodyExt::addForceAtPos(*vehicleBody, totalForce, origin);

	// Consumimos el torque y el frenado de este frame
	accDriveTorque = 0;
	brakeInput = 0;
}

void Wheel::updateSuspension(float dt)
{
	const physx::PxVec3 origin = getMountPointGlobal();

	// Lanzamos un rayo para ver el punto de contacto de la rueda con el suelo
	const float raycastLenth = wheelRadius + suspRestLength;
	physx::PxRaycastBuffer hitData;
	isGrounded = Physics::get().raycast(origin, { 0.f, -1.f, 0.f }, raycastLenth, hitData);

	// Si el rayo no ha contactado con el suelo la rueda esta en el aire no hacemos nada
	if (!isGrounded){
		wheelLoad = 0;
		suspLength = suspRestLength;
		suspPrevCompression = 0;
		return;
	}

	// Calculamos cuanto se comprime la suspension dada la nueva posicion de la rueda
	const float compression = raycastLenth - hitData.block.distance;
	suspLength = std::fmin(std::fmax(hitData.block.distance - wheelRadius, 0.f), suspRestLength);

	// Calculamos la velocidad a la que se ha comprimido la suspension
	const float compressionVel = (compression - suspPrevCompression) / dt;
	suspPrevCompression = compression;

	// Aplicamos una fuerza correspondiente a la compresion en el eje Y del vehiculo
	// F = k*x + c*v
	wheelLoad = physx::PxMax(0.f, suspStiffness * compression + suspDamping * compressionVel);
	PxVec3 globalSuspensionForce = vehicleBody->getGlobalPose().rotate({ 0.f, wheelLoad, 0.f });
	physx::PxRigidBodyExt::addForceAtPos(*vehicleBody, globalSuspensionForce, getMountPointGlobal());
}

void Wheel::render()
{
	// Obtenemos la posicion global de la rueda
	const physx::PxVec3 wheelLocalMountPoint = mountPoint + physx::PxVec3(0, -suspLength, 0);
	const physx::PxTransform wheelGlobPos = vehicleBody->getGlobalPose() *
		physx::PxTransform(wheelLocalMountPoint) *
		physx::PxTransform(physx::PxQuat(steer, { 0.f, 1.f, 0.f })) * // Rotamos visualmente la rueda segun el giro
		physx::PxTransform(physx::PxQuat(wheelRotation, { 1.f, 0.f, 0.f })); // Rotamos la rueda segun la distancia que se mueve

	// Obtenemos el modelo
	Model& wheelMesh = ModelLibrary::get().getModel(tireMeshName);
	physx::PxVec3 scale;
	if (flipMesh) scale = wheelScale.multiply({ -1.f, 1.f, 1.f });
	else scale = wheelScale;

	// Renderizamos
	Renderer::get().renderMesh(wheelMesh, wheelGlobPos, scale);
	// Tambien pintamos las particulas
	for (Particle* p : smokeSys)
	{
		p->render();
	}
}

void Wheel::drawGui()
{
	ImGui::PushID(this);

	ImGui::Text("Slip Ratio: %2.2f, SlipAngle %2.2f", slipRatio, slipAngle);

	ImGui::PlotLines("##Pacejka",
		[](void* data, int i) -> float
		{
			Wheel* w = static_cast<Wheel*>(data);
			const float x = -1.0f + 2.f * i / 99.f; // de -1.5 a 1.5
			return w->pacejka(w->tiresFrictionCoeff * w->wheelLoad, 1.4f, 3.f, -0.2f, x);
		},
		this,               // llega a la lambda como data
		100,                // numero de puntos
		0,                  // offset
		"Pacejka",
		-8000.f, 8000.f,    // escala vertical (N)
		{ 100.f, 100.f });

	ImGui::SameLine();
	if (ImGui::VSliderFloat("##Radius", { 25.f, 100.f}, &wheelRadius, 0.01f, 2.f, "%.2f m"))
	{
		setWheelRadius(wheelRadius); // to update the wheel scale 
	}

	ImGui::SameLine();
	ImGui::VSliderFloat("##TireFrictionCoeff", { 25.f, 100.f }, &tiresFrictionCoeff, 0.0f, 1.f, "%.2f tire grip");

	ImGui::SameLine();
	ImGui::VSliderFloat("##SuspRestLength", { 25.f, 100.f }, &suspRestLength, 0.0f, 1.f, "%.2f m susp rest");

	ImGui::SameLine();
	ImGui::VSliderFloat("##SuspStiffness", { 25.f, 100.f }, &suspStiffness, 0.0f, 100000.f, "%.2f N/m susp stiff");

	ImGui::SameLine();
	ImGui::VSliderFloat("##SuspDamping", { 25.f, 100.f }, &suspDamping, 0.0f, 10000.f, "%.2f N·s/m susp damp");

	ImGui::SameLine();
	char overlay[64];
	sprintf(overlay, "%.2f/%.2f", finalForceApplied, wheelLoad * tiresFrictionCoeff);
	const float maxForce = wheelLoad * tiresFrictionCoeff;
	ImGui::ProgressBar(maxForce > 0.f ? finalForceApplied / maxForce : 0.f, { 150.f, 100.f }, overlay);
	ImGui::PopID();
}

// Devuelve la velocidad lineal del cuerpo en el punto de montaje de la rueda
float Wheel::getWheelAngularVelocity() const
{
	return wheelAngVel;
}

void Wheel::setWheelRadius(float radius)
{
	wheelRadius = radius;
	wheelInertia = 0.5f * wheelMass * wheelRadius * wheelRadius;

	// Corregimos las escala para que se vea correctamente respecto al nuevo radio
	Model& wheelMesh = ModelLibrary::get().getModel(tireMeshName);
	const physx::PxVec3 bounds = wheelMesh.getBoundingBox();
	physx::PxVec3 newScale(1, wheelRadius / bounds.y, wheelRadius / bounds.z);
	wheelScale = newScale;
}

// Devuelve la posicion de la rueda en el sistema de referencia global
physx::PxVec3 Wheel::getMountPointGlobal() const
{
	return vehicleBody->getGlobalPose().transform(mountPoint);
}

float Wheel::pacejka(float D, float C, float B, float E, float x)
{
	// Calcula la formula magica de pacejka
	return D * physx::PxSin(C * physx::PxAtan(B*x - E*(B*x - physx::PxAtan(B*x))));
}

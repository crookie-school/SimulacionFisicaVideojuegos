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
	brakeCoeff(desc.brakeCoeff),
	suspLength(desc.suspRestLength),
	tireMeshName(desc.meshName),
	flipMesh(desc.flipMesh),
	smokeSys(),
	smokeGen(20, ParticleGenerationConfig{
			1.f, 0.f,
			{0, 0, 0}, {1, 0, 1},
			GeneratorShape::Point, GeneratorVelType::Independent,
			{0, 5, 0}, {1, 1, 1}, 0, 0,
			2.f, 0.5f,
			0.7f, 0.f,
			{1.f, 1.f, 1.f, 1.f}, {0.1f, 0.1f, 0.15f, 0.f},
			0.05f, 0.2f
		})
{
	setWheelRadius(desc.wheelRadius);
}

// Aplica un torque a la rueda
void Wheel::applyTorque(float torque)
{
	if (!isGrounded) return;

	// Pasamos de torque a fuerza final y la acumulamos
	const float driveStrength = torque / wheelRadius;
	longitudinalForce += driveStrength;
}

// Aplica una fuerza de frenado
void Wheel::applyBrake(float brakeAmount, float dt)
{
	if (!isGrounded) return;

	// Punto de montaje en coordenadas globales
	const physx::PxVec3 mountPointGlobal = getMountPointGlobal();

	// Obtenemos la velocidad del vehiculo (sist. ref. global) y la direccion en la que mira la rueda (tambien en sist. ref. global)
	const physx::PxVec3 forwardGlobal = vehicleBody->getGlobalPose().rotate(physx::PxQuat(steer, { 0, 1, 0 }).rotate(forward)); // Cogemos la direccion en coordenadas globales de la rueda
	const physx::PxVec3 vel = physx::PxRigidBodyExt::getVelocityAtPos(*vehicleBody, mountPointGlobal); // Cogemos la velocidad actual del cuerpo en la posicion de la rueda
	const float vForward = vel.dot(forwardGlobal);

	// Calculamos una fuerza que intenta detener el coche instantaneamente
	const float massOnWheel = wheelLoad / 9.81f;

	// Calculamos la fuerza de frenado producida
	float brakeStrength = -vForward * massOnWheel * brakeCoeff * brakeAmount / dt;
	brakeStrength = physx::PxClamp(brakeStrength, -wheelLoad*tiresFrictionCoeff, wheelLoad * tiresFrictionCoeff);
	longitudinalForce += brakeStrength;
}

void Wheel::update(float dt)
{
	// Actualizamos el humo
	smokeSys.update(dt);

	// Reiniciamos el presupuesto de agarre
	wheelGripBudget = 0;

	// Posicion de origen de la rueda (global)
	const physx::PxVec3 origin = getMountPointGlobal();

	// Lanzamos un rayo para ver el punto de contacto de la rueda con el suelo
	const float raycastLenth = wheelRadius + suspRestLength;
	physx::PxRaycastBuffer hitData;
	isGrounded = Physics::get().raycast(origin, { 0.f, -1.f, 0.f }, raycastLenth, hitData);

	// Si el rayo no ha contactado con el suelo la rueda esta en el aire no hacemos nada
	if (!isGrounded)
	{
		wheelLoad = 0;
		suspLength = suspRestLength;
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
	applyForceToCarInMountPoint({ 0.f, wheelLoad, 0.f });

	// Obtenemos la velocidad del vehiculo (sist. ref. global) y la direccion en la que mira la rueda (tambien en sist. ref. global)
	const physx::PxVec3 forwardGlobal = vehicleBody->getGlobalPose().rotate(physx::PxQuat(steer, { 0, 1, 0 }).rotate(forward)); // Cogemos la direccion en coordenadas globales de la rueda
	const physx::PxVec3 sideGlobal = vehicleBody->getGlobalPose().rotate({ 0.f, 1.f, 0.f }).cross(forwardGlobal); // Cogemos el vector perpendicular de la direccion de la rueda, tambien en global
	const physx::PxVec3 vel = physx::PxRigidBodyExt::getVelocityAtPos(*vehicleBody, origin); // Cogemos la velocidad actual del cuerpo en la posicion de la rueda

	// Calculamos la cantidad de velocidad que hay en los ejes de cada rueda
	const float vForward = vel.dot(forwardGlobal);
	const float vSide = vel.dot(sideGlobal);

	// Calculamos la resistencia al rodamiento (resistencia al movimiento de frente)
	const float crr = rollResistanceCoeff + rollResistanceSpeedCoeff * vel.magnitude();
	const float rollResStrength = -crr * wheelLoad * physx::PxSign(vForward);
	longitudinalForce += rollResStrength;

	// Calculamos la fuerza total longitudinal
	//longitudinalForce = consumeGrip(longitudinalForce);

	// Calculamos la resistencia al derrape (resistencia al movimiento lateral)
	const float massOnTheWheel = wheelLoad / 9.81f;
	float sideSlideResStrength = -vSide * massOnTheWheel / dt;
	sideSlideResStrength = PxClamp(sideSlideResStrength, -tiresFrictionCoeff * wheelLoad, tiresFrictionCoeff * wheelLoad);
	//sideSlideResStrength = consumeGrip(sideSlideResStrength);

	// Aplicamos las fuerzas
	const physx::PxVec3 forwAxisForce = forwardGlobal * longitudinalForce;
	const physx::PxVec3 sideAxisForce = sideGlobal * sideSlideResStrength;
	physx::PxVec3 totalForce = forwAxisForce + sideAxisForce;
	wheelGripBudget = totalForce.magnitude();
	if (totalForce.magnitude() > tiresFrictionCoeff * wheelLoad)
	{
		totalForce.normalize();
		totalForce *= tiresFrictionCoeff * wheelLoad;

		smokeGen.setPosition(hitData.block.position);
		smokeGen.setVelocity(-vel * 0.3f);
		smokeGen.generate(smokeSys, 1);
	}
	physx::PxRigidBodyExt::addForceAtPos(*vehicleBody, totalForce, origin);

	longitudinalForce = 0;

	// Integramos la rotacion de la rueda (para el render)
	totalRotation += (vForward / wheelRadius) * dt;
	totalRotation = std::fmod(totalRotation, physx::PxTwoPi);
}

void Wheel::render()
{
	// Obtenemos la posicion global de la rueda
	const physx::PxVec3 wheelLocalMountPoint = mountPoint + physx::PxVec3(0, -suspLength, 0);
	const physx::PxTransform wheelGlobPos = vehicleBody->getGlobalPose() *
		physx::PxTransform(wheelLocalMountPoint) *
		physx::PxTransform(physx::PxQuat(steer, { 0.f, 1.f, 0.f })) * // Rotamos visualmente la rueda segun el giro
		physx::PxTransform(physx::PxQuat(totalRotation, { 1.f, 0.f, 0.f })); // Rotamos la rueda segun la distancia que se mueve

	// Obtenemos el modelo
	Model& wheelMesh = ModelLibrary::get().getModel(tireMeshName);
	physx::PxVec3 scale;
	if (flipMesh) scale = wheelScale.multiply({ -1.f, 1.f, 1.f });
	else scale = wheelScale;

	// Renderizamos
	Renderer::get().renderMesh(wheelMesh, wheelGlobPos, scale);
	// Tambien pintamos las particulas
	for (auto it = smokeSys.begin(); it != smokeSys.end(); ++it) {
		(*it)->render();
	}
}

void Wheel::drawGui()
{
	ImGui::PushID(this);
	suspensionLengthSamples.push_back(suspPrevCompression);
	if (suspensionLengthSamples.size() > 50) suspensionLengthSamples.erase(suspensionLengthSamples.begin());
	char overlay[32];
	sprintf(overlay, "compression %f", suspPrevCompression);
	ImGui::PlotLines("##CompressionPlot", 
		suspensionLengthSamples.data(), 
		suspensionLengthSamples.size(), 
		0, overlay, -0.5f, 0.5f, {100.f, 100.f});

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
	sprintf(overlay, "%.2f/%.2f", wheelGripBudget, wheelLoad * tiresFrictionCoeff);
	const float maxForce = wheelLoad * tiresFrictionCoeff;
	ImGui::ProgressBar(maxForce > 0.f ? wheelGripBudget / maxForce : 0.f, { 150.f, 100.f }, overlay);
	ImGui::PopID();
}

// Devuelve la velocidad lineal del cuerpo en el punto de montaje de la rueda
float Wheel::getWheelAngularVelocity() const
{
	const physx::PxVec3 linVel = physx::PxRigidBodyExt::getVelocityAtPos(*vehicleBody, getMountPointGlobal());

	return linVel.magnitude() / wheelRadius;
}

void Wheel::setWheelRadius(float radius)
{
	wheelRadius = radius;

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

// Aplica una fuerza local en el cuerpo
void Wheel::applyForceToCarInMountPoint(const physx::PxVec3& localForce)
{
	const physx::PxVec3 forceGlobal = vehicleBody->getGlobalPose().rotate(localForce);

	physx::PxRigidBodyExt::addForceAtPos(*vehicleBody, forceGlobal, getMountPointGlobal());
}

// Consume agarre y devuelve la fuerza que puede producir realmente
float Wheel::consumeGrip(const float& forceDesired)
{
	// Cuanto agarre queda del maximo
	float gripRemaining = fmax(0.f, tiresFrictionCoeff * wheelLoad - wheelGripBudget);

	// Limitamos la fuerza deseada al agarre que queda
	const float finalForce = physx::PxClamp(forceDesired, -gripRemaining, gripRemaining);

	// Acumulamos el agarre usado
	wheelGripBudget += fabs(finalForce);

	// Devolvemos la fuerza resultante
	return finalForce;
}

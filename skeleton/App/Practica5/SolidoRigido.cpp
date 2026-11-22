#include "SolidoRigido.h"

SolidoRigido::SolidoRigido(PxRigidActor* actor, const PxVec4& color, const std::string& nombre, float vidaMax)
{
	_actor = actor;
	_nombre = nombre;
	_vida = 0.0f;
	_vidaMax = vidaMax;
	_color = color;
}

SolidoRigido::~SolidoRigido()
{
	_actor->release();
}

void SolidoRigido::aplicarParPuro(Vector3D par)
{
	PxRigidDynamic* d = comprobarDinamico();
	if (d) d->addTorque(par);
}

void SolidoRigido::aplicarFuerza(Vector3D fuerza)
{
	PxRigidDynamic* d = comprobarDinamico();
	if (d) d->addForce(fuerza);
}

void SolidoRigido::bloquearTraslacion()
{
	PxRigidDynamic* d = comprobarDinamico();
	if (d) d->setRigidDynamicLockFlags(PxRigidDynamicLockFlag::eLOCK_LINEAR_X | PxRigidDynamicLockFlag::eLOCK_LINEAR_Y | PxRigidDynamicLockFlag::eLOCK_LINEAR_Z);
}

Vector3D SolidoRigido::calcularInerciaCaja(float masa, Vector3D mitades)
{
	mitades *= 2;

	// TODO Actividad 2: usa la formula del cuboide solido del Anexo (a partir de las semi-medidas "mitades") para
	// devolver el tensor de inercia (Ix,Iy,Iz). De momento devuelve un valor cualquiera para que compile.
	return Vector3D(
		(masa / 12) * (mitades.getZ() * mitades.getZ() + mitades.getY() * mitades.getY()),
		(masa / 12) * (mitades.getX() * mitades.getX() + mitades.getZ() * mitades.getZ()),
		(masa / 12) * (mitades.getX() * mitades.getX() + mitades.getY() * mitades.getY())
	);
}

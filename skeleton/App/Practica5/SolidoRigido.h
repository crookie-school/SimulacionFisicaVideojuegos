#pragma once
#include <string>
#include <PxPhysicsAPI.h>
#include "../../Framework/Vector3D.h"
#include "../../Framework/Render/Renderer.h"

using namespace physx;

// Envoltorio sobre un actor de PhysX (estatico o dinamico) que le añade dibujado y tiempo de vida.
class SolidoRigido {
public:
	SolidoRigido(PxRigidActor* actor, const PxVec4& color, const std::string& nombre = "solido", float vidaMax = -1.0f);
	virtual ~SolidoRigido();

	inline bool esDinamico() const { return _actor->is<PxRigidDynamic>() != nullptr; }
	inline PxRigidDynamic* comprobarDinamico() const { return _actor->is<PxRigidDynamic>(); }
	inline PxRigidActor* getActor() const { return _actor; }
	inline Vector3D getPosicion() const { return _actor->getGlobalPose().p; }
	inline PxTransform getTransform() const { return _actor->getGlobalPose(); }

	inline void actualizarVida(float t) { _vida += t; }
	// Si vidaMax es negativa el solido no muere nunca por tiempo (p.ej. un suelo estatico).
	inline bool debeMorir() const { return _vidaMax >= 0.0f && _vida > _vidaMax; }

	// Aplica un par puro (no produce fuerza lineal). Solo tiene efecto si el solido es dinamico.
	void aplicarParPuro(Vector3D par);
	void aplicarFuerza(Vector3D fuerza);

	// Bloquea la traslacion del solido dejando libre la rotacion (aisla el efecto de un par).
	void bloquearTraslacion();

	static Vector3D calcularInerciaCaja(float masa, Vector3D mitades);

	std::string _nombre;

	void render()
	{
		Renderer::get().renderActor(_actor, false, _color);
	}

protected:
	PxVec4 _color;
	PxRigidActor* _actor;
	float _vida;
	float _vidaMax;
};

#include "SistemaSolidoRigido.h"
#include "../../Framework/Physics.h"

SistemaSolidoRigido::SistemaSolidoRigido(const Vector3D& generatorPos, float frecuencia) : _u(-1.0f, 1.0f)
{
	_generando = false;
	_frecuencia = frecuencia;
	_tiempoDesdeUltimo = 0.0f;
	_densidad = 1.0f;

	_gravedadActiva = false;
	_vientoActivo = false;
	_torbellinoActivo = false;
	_explosionActivo = false;

	_origen = generatorPos;
	_velocidadMedia = Vector3D(0.0f, 0.0f, 0.0f);
}

SistemaSolidoRigido::~SistemaSolidoRigido()
{
	for (auto s : _solidos) delete s;
	_solidos.clear();
}

void SistemaSolidoRigido::update(float t)
{
	_tiempoDesdeUltimo += t;
	if (_generando && _tiempoDesdeUltimo > _frecuencia) {
		generadorSR();
		_tiempoDesdeUltimo = 0.0f;
	}

	// Aplica todas las fuerzas registradas (gravedad, viento, torbellino) ANTES de que main.cpp
	// llame a gScene->simulate(), para que PhysX las tenga en cuenta en este paso.
	_registro.updateForces();

	for (auto it = _solidos.begin(); it != _solidos.end();) {
		(*it)->actualizarVida(t);
		if ((*it)->debeMorir() || (*it)->getPosicion().getY() < -50.0f) {
			_registro.deleteSolidoRegistry(*it);
			delete *it;
			it = _solidos.erase(it);
		} else {
			++it;
		}
	}
}

void SistemaSolidoRigido::render()
{
	for (auto solido : _solidos) 
		if(solido) solido->render();
}

SolidoRigido* SistemaSolidoRigido::agregar(SolidoRigido* solido)
{
	_solidos.push_back(solido);
	if (_gravedadActiva) _registro.addRegistry(&_gravedad, solido);
	if (_vientoActivo) _registro.addRegistry(&_viento, solido);
	if (_torbellinoActivo) _registro.addRegistry(&_torbellino, solido);
	if (_explosionActivo) _registro.addRegistry(&_explosion, solido);

	return solido;
}

SolidoRigido* SistemaSolidoRigido::agregar(physx::PxRigidActor* actor)
{
	return agregar(new SolidoRigido(actor, { 1.f, 1.f, 1.f, 1.f }));
}

void SistemaSolidoRigido::activarGeneracion(bool activa)
{
	_generando = activa;
}

void SistemaSolidoRigido::setDensidad(float densidad)
{
	_densidad = densidad > 0.05f ? densidad : 0.05f;
}

void SistemaSolidoRigido::activarGravedad(bool activa)
{
	_gravedadActiva = activa;
}

void SistemaSolidoRigido::activarViento(bool activa, Vector3D vel)
{
	_vientoActivo = activa;
	_viento.setVelocidad(vel);
}

void SistemaSolidoRigido::activarTornado(bool activa)
{
	_torbellinoActivo = activa;
}

void SistemaSolidoRigido::activarExplosion(bool activa, Vector3D pos)
{
	_explosionActivo = activa;
	_explosion.setPosition(pos);
}

void SistemaSolidoRigido::generadorSR()
{
	// Probad a cambiar estas dos constantes para ver como afecta.
	const float media = 0.0f;
	const float desviacion = 2.0f;
	std::normal_distribution<float> gauss(media, desviacion);

	Vector3D pos = _origen + Vector3D(_u(_rng), 0.0f, _u(_rng)) * 5.0f;
	Vector3D vel = _velocidadMedia + Vector3D(gauss(_rng), gauss(_rng), gauss(_rng));
	PxVec4 color(0.2f, 0.6f, 1.0f, 1.0f);

	SolidoRigido* nuevo = crearCajaDinamica(PxTransform(pos), Vector3D(1.0f, 1.0f, 1.0f), _densidad, color, 15.0f);
	nuevo->comprobarDinamico()->setLinearVelocity(vel);

	agregar(nuevo);
}

SolidoRigido* SistemaSolidoRigido::crearCajaDinamica(PxTransform pose, Vector3D mitades, float densidad, PxVec4 color, float vidaMax)
{
	// Creamos el solido rigido (SR) de Physx segun lo visto en la teoria.
	PxRigidDynamic* actor = Physics::get().createDynamicRigidbody(pose);
	PxShape* forma = Physics::get().createShape(PxBoxGeometry(mitades), nullptr);
	actor->attachShape(*forma);
	PxRigidBodyExt::updateMassAndInertia(*actor, densidad);

	// Generamos un renderizado visual del SR dentro de nuestro espacio de renderizado.
	return new SolidoRigido(actor, color, "caja", vidaMax);
}

SolidoRigido* SistemaSolidoRigido::crearCajaEstatica(PxTransform pose, Vector3D mitades, PxVec4 color)
{
	// Genero un solido rigido estatico (SR) de Physx segun lo visto en la teoria.
	PxRigidStatic* actor = Physics::get().createStaticRigidbody(pose);
	PxShape* forma = Physics::get().createShape(PxBoxGeometry(mitades), nullptr);
	actor->attachShape(*forma);

	// Genero un renderizado visual del SR dentro de nuestro espacio de renderizado.
	return new SolidoRigido(actor, color, "suelo", -1.0f);
}

SolidoRigido* SistemaSolidoRigido::crearCajaDinamicaInerciaManual(PxTransform pose, Vector3D mitades, float masa, Vector3D inercia, PxVec4 color, float vidaMax)
{
	PxRigidDynamic* actor = Physics::get().createDynamicRigidbody(pose);
	PxShape* forma = Physics::get().createShape(PxBoxGeometry(mitades), nullptr);
	actor->attachShape(*forma);
	actor->setMass(masa);
	actor->setMassSpaceInertiaTensor(inercia);

	return new SolidoRigido(actor, color, "caja_inercia", vidaMax);
}

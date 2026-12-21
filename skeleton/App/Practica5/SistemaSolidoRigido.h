#pragma once
#include <vector>
#include <random>
#include "SolidoRigido.h"
#include "GravedadSR.h"
#include "VientoSR.h"
#include "TorbellinoSR.h"
#include "ExplosionSR.h"
#include "RegistroFuerzasSR.hpp"

// Gestiona un conjunto de solidos rigidos: los genera automaticamente, les activa las fuerzas
// del sistema y los elimina cuando mueren. Es el equivalente a vuestro ParticleSystem.
class SistemaSolidoRigido {
public:
	SistemaSolidoRigido(const Vector3D& generatorPos = {0.f ,20.f, 0.f}, float frecuencia = 1.f);
	~SistemaSolidoRigido();

	// Genera (si toca), aplica fuerzas y limpia los solidos muertos. Llamadlo cada frame antes de gScene->simulate().
	void update(float t);
	void render();

	// Añade un solido creado fuera del sistema (p.ej. con una tecla) para que el sistema lo gestione:
	// lo registra con la gravedad y/o el viento SOLO si estan activos para el sistema (por defecto,
	// ninguno lo esta: un solido nuevo usa la gravedad automatica de PhysX hasta que activeis la manual).
	SolidoRigido* agregar(SolidoRigido* solido);
	SolidoRigido* agregar(physx::PxRigidActor * actor);

	void activarGeneracion(bool activa);
	void setDensidad(float densidad);
	inline float getDensidad() const { return _densidad; }
	Vector3D getPosition() const { return _origen; }

	// La gravedad se trata como cualquier otro generador de fuerza: activarla aqui solo la registra
	// para los solidos nuevos que se añadan al sistema; sois vosotros quienes debeis aseguraros de no
	// tener a la vez la gravedad automatica de PhysX (PxActorFlag::eDISABLE_GRAVITY) y esta activas,
	// o el solido caera con el doble de aceleracion.
	void activarGravedad(bool activa);
	void activarViento(bool activa, Vector3D vel = Vector3D(20.0f, 0.0f, 0.0f));
	void activarTornado(bool activa);
	void activarExplosion(bool activa, Vector3D pos = { 0, 0, 0 });

	inline const std::vector<SolidoRigido*>& getSolidos() const { return _solidos; }

	// Creacion de solidos rigidos (los generadores de fuerza solo se encargan de aplicarles fuerzas).
	static SolidoRigido* crearCajaDinamica(PxTransform pose, Vector3D mitades, float densidad, PxVec4 color, float vidaMax = -1.0f);
	static SolidoRigido* crearCajaEstatica(PxTransform pose, Vector3D mitades, PxVec4 color);
	static SolidoRigido* crearCajaDinamicaInerciaManual(PxTransform pose, Vector3D mitades, float masa, Vector3D inercia, PxVec4 color, float vidaMax = -1.0f);

	std::vector<SolidoRigido*>::iterator begin() { return _solidos.begin(); }
	std::vector<SolidoRigido*>::iterator end() { return _solidos.end(); }

protected:
	// Genera un nuevo solido en una posicion con dispersion uniforme y con una velocidad que sigue una
	// distribucion gaussiana (media y desviacion tipica definidas como constantes dentro de la funcion).
	void generadorSR();

	std::vector<SolidoRigido*> _solidos;

	RegistroFuerzasSR _registro;
	GravedadSR _gravedad;
	VientoSR _viento;
	TorbellinoSR _torbellino;
	ExplosionSR _explosion;

	bool _generando;
	float _frecuencia; // segundos entre generaciones
	float _tiempoDesdeUltimo;
	float _densidad;

	bool _gravedadActiva;
	bool _vientoActivo;
	bool _torbellinoActivo;
	bool _explosionActivo;

	Vector3D _origen;
	Vector3D _velocidadMedia;

	std::mt19937 _rng;
	std::uniform_real_distribution<float> _u;
};

#pragma once
#include "../../Framework/Scene/Scene.h"
#include "../Practica5/SolidoRigido.h"
#include "../Practica5/SistemaSolidoRigido.h"

class EscenaSolidosRigidos : public Scene
{
public:
    using Scene::Scene;

    void init() override
    {
		camera->setCameraPosition({ 40, 40, 40 }, { -40, -40, -40 });
        _sistema = new SistemaSolidoRigido();
    }

    void update(double dt) override
    {
        if (!_activa) return;

		handleInput();

        _sistema->update(dt);
    }

    void handleInput()
    {
		if (Input::get().wasKeyJustPressed('h'))
		{
			_activa = !_activa;
		}

		if (!_activa) return;

		if (Input::get().wasKeyJustPressed('q'))
		{
			static bool activo = false;
			activo = !activo;
			_sistema->activarGravedad(activo);
		}

		if (Input::get().wasKeyJustPressed('j'))
		{
			static bool activo = false;
			activo = !activo;
			_sistema->activarViento(activo);
		}

		if (Input::get().wasKeyJustPressed('k'))
		{
			static bool activo = false;
			activo = !activo;
			_sistema->activarTornado(activo);
		}

		if (Input::get().wasKeyJustPressed('l'))
		{
			static bool activo = false;
			activo = !activo;
			_sistema->activarExplosion(activo, {0, 0, 0});
		}

		if (Input::get().wasKeyJustPressed('x'))
		{
			_sistema->agregar(SistemaSolidoRigido::crearCajaDinamica(PxTransform(Vector3D(0.0f, 20.0f, 0.0f)), Vector3D(1.0f, 1.0f, 1.0f), 1.0f, PxVec4(0.9f, 0.2f, 0.2f, 1.0f), 8.0f));
		}

		if (Input::get().wasKeyJustPressed('e'))
		{
			delete _suelo;
			_suelo = SistemaSolidoRigido::crearCajaEstatica(PxTransform(Vector3D(0.0f, 0.0f, 0.0f)), Vector3D(20.0f, 0.5f, 20.0f), PxVec4(0.6f, 0.6f, 0.6f, 1.0f));
		}

		if (Input::get().wasKeyJustPressed('r'))
		{
			_sistema->activarGeneracion(true);
		}

		if (Input::get().wasKeyJustPressed('t'))
		{
			_sistema->setDensidad(_sistema->getDensidad() * 1.5f);
		}

		if (Input::get().wasKeyJustPressed('y'))
		{
			_sistema->setDensidad(_sistema->getDensidad() / 1.5f);
		}

		if (Input::get().wasKeyJustPressed('u'))
		{
			delete _bloqueado;
			_bloqueado = SistemaSolidoRigido::crearCajaDinamica(PxTransform(Vector3D(0.0f, 15.0f, 0.0f)), Vector3D(3.0f, 0.3f, 1.0f), 1.0f, PxVec4(0.2f, 0.9f, 0.2f, 1.0f));
			// No lo añadimos al sistema (_sistema->agregar), asi que no queda registrado con ningun generador
			// de fuerza: no recibira gravedad ni ninguna otra fuerza continua salvo lo que le apliquemos aqui.
			_bloqueado->bloquearTraslacion();
		}

		if (Input::get().wasKeyJustPressed('i'))
		{
			_bloqueado->aplicarParPuro(Vector3D(0.0f, 300.0f, 0.0f));
			if (_bloqueadoInerciaManual) _bloqueadoInerciaManual->aplicarParPuro(Vector3D(0.0f, 300.0f, 0.0f));
		}

		if (Input::get().wasKeyJustPressed('o'))
		{
			delete _bloqueadoInerciaManual;
			{
				// Si calcularInerciaCaja esta bien, este solido girara igual que aquel.
				Vector3D mitades(3.0f, 0.3f, 1.0f);
				float masa = 7.2f;
				Vector3D inercia = SolidoRigido::calcularInerciaCaja(masa, mitades);
				_bloqueadoInerciaManual = SistemaSolidoRigido::crearCajaDinamicaInerciaManual(PxTransform(Vector3D(10.0f, 15.0f, 0.0f)), mitades, masa, inercia, PxVec4(0.9f, 0.9f, 0.2f, 1.0f));
			}
			// Tampoco se añade al sistema: sin gravedad ni ninguna otra fuerza continua salvo el par de la tecla 8.
			_bloqueadoInerciaManual->bloquearTraslacion();
		}

		if (Input::get().wasKeyJustPressed('p'))
		{
			delete _sistema;
			delete _suelo;
			delete _bloqueado;
			delete _bloqueadoInerciaManual;
			_sistema = new SistemaSolidoRigido();
			_suelo = nullptr;
			_bloqueado = nullptr;
			_bloqueadoInerciaManual = nullptr;
		}
    }

    void render() override {
        if(_suelo) _suelo->render();
		if(_sistema) _sistema->render();
		if(_bloqueado) _bloqueado->render();
		if(_bloqueadoInerciaManual) _bloqueadoInerciaManual->render();
    }

    void cleanup() override
    {
        delete _sistema; _sistema = nullptr;
        delete _suelo; _suelo = nullptr;
        delete _bloqueado; _bloqueado = nullptr;
        delete _bloqueadoInerciaManual; _bloqueadoInerciaManual = nullptr;
    }

private:
    bool _activa;

    SistemaSolidoRigido* _sistema = nullptr;
    SolidoRigido* _suelo = nullptr;
    SolidoRigido* _bloqueado = nullptr; // Actividad 3: solido con la traslacion bloqueada, inercia automatica de PhysX
    SolidoRigido* _bloqueadoInerciaManual = nullptr; // Actividad 3: igual que _bloqueado pero con inercia calculada a mano
};
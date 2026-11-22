#pragma once
#include "../../Framework/Scene/Scene.h"
#include "../Practica5/SolidoRigido.h"
#include "../../Framework/Physics.h"
#include <vector>

class EjerciciosCuaterniones : public Scene
{
public:
	using Scene::Scene;

	virtual void init() override {
		camera->setCameraPosition({ 40, 40, 40 }, { -1, -1, -1 });
	}

	virtual void cleanup() override
	{
		limpiar();
	}

	virtual void update(double dt) override
	{
		handleInput();
	}

	virtual void render() override
	{
		for (auto solido : _marcadores) solido->render();
	}

	void handleInput()
	{
		const PxQuat ROT_30_X(PxPi / 6.0f, Vector3D(1.0f, 0.0f, 0.0f));

		if (Input::get().wasKeyJustPressed('c'))
			_activa = !_activa;

		if (!_activa) return;

		if (Input::get().wasKeyJustPressed('q')){
			limpiar();
			comprobarRotacion(1, 0, ejercicio1a(), PxQuat(PxPi / 6.0f, Vector3D(1.0f, 0.0f, 0.0f)));
			comprobarRotacion(1, 1, ejercicio1b(), PxQuat(PxPi / 3.0f, Vector3D(0.0f, 1.0f, 0.0f)));
			comprobarRotacion(1, 2, ejercicio1c(), PxQuat(PxPi, Vector3D(0.0f, 0.0f, 1.0f)));
		}

		if (Input::get().wasKeyJustPressed('x'))
		{
			limpiar();
			comprobarRotacion(2, 0, ejercicio2(), ROT_30_X);

		}

		if (Input::get().wasKeyJustPressed('e'))
		{
			limpiar();
			comprobarRotacion(3, 0, ejercicio3(), ROT_30_X);
			
		}

		if (Input::get().wasKeyJustPressed('r'))
		{
			limpiar();
			comprobarRotacion(4, 0, ejercicio4(), ROT_30_X);
			
		}

		if (Input::get().wasKeyJustPressed('t'))
		{
			limpiar();
			comprobarRotacion(5, 0, ejercicio5(), ROT_30_X);
			
		}

		if (Input::get().wasKeyJustPressed('y'))
		{
			limpiar();
			comprobarRotacion(6, 0, ejercicio6(), PxQuat(PxPi / 4.0f, Vector3D(0.0f, 0.0f, 1.0f)));
			
		}

		if (Input::get().wasKeyJustPressed('u'))
		{
			limpiar();
			PxQuat esperado7 = PxQuat(50.0f * PxPi / 180.0f, Vector3D(1.0f, 0.0f, 0.0f)) * PxQuat(25.0f * PxPi / 180.0f, Vector3D(0.0f, 1.0f, 0.0f));
			comprobarRotacion(7, 0, ejercicio7(), esperado7);
			
		}

		if (Input::get().wasKeyJustPressed('i'))
		{
			limpiar();
			PxQuat esperado8 = PxQuat(50.0f * PxPi / 180.0f, Vector3D(1.0f, 0.0f, 0.0f)) * PxQuat(25.0f * PxPi / 180.0f, Vector3D(0.0f, 1.0f, 0.0f));
			comprobarRotacion(8, 0, ejercicio8(), esperado8);
			
		}

		if (Input::get().wasKeyJustPressed('o'))
		{
			limpiar();
			PxQuat q(0.0f, 0.22f, 0.0f, 0.98f); // x,y,z,w segun el constructor de PxQuat
			Vector3D esperado9_1 = q.getNormalized().rotate(Vector3D(10.0f, 20.0f, 30.0f));
			comprobarPosicion(9, 0, ejercicio9_1(), esperado9_1);
			comprobarPosicion(9, 1, ejercicio9_2(), Vector3D(0.0f, 0.0f, 0.0f));
			
		}
	}

#pragma region Ejercicios_de_cuaterniones
	// TODO: completa cada ejercicio (ver el enunciado de la Practica 5). Devuelve el cuaternion que da la solucion.
	static PxQuat ejercicio1a()
	{
		// TODO: matriz de rotacion de 30 grados respecto al eje "x".
		float a = PxPi / 6.0f; // 30 grados
		PxMat33 m(Vector3D(1.0f, 0.0f, 0.0f), Vector3D(0.0f, PxCos(a), PxSin(a)), Vector3D(0.0f, -PxSin(a), PxCos(a))); // Cambia la matriz a la que hayas calculado
		return PxQuat(m);
	}

	static PxQuat ejercicio1b()
	{
		// TODO: matriz de rotacion de 60 grados respecto al eje "y".
		float a = PxPi / 3.0f; // 60 grados
		PxMat33 m(Vector3D(PxCos(a), 0.0f, -PxSin(a)), Vector3D(0.0f, 1.f, 0.f), Vector3D(PxSin(a), 0.f, PxCos(a))); // Cambia la matriz a la que hayas calculado
		return PxQuat(m); // Cambia PxIdentity por m cuando la tengas definida (ver ejemplo arriba)
	}

	static PxQuat ejercicio1c()
	{
		// TODO: matriz de rotacion de 180 grados respecto al eje "z".
		float a = PxPi; // 60 grados
		PxMat33 m(Vector3D(PxCos(a), PxSin(a), 0.f), Vector3D(-PxSin(a), PxCos(a), 0.f), Vector3D(0.f, 0.f, 1.f)); // Cambia la matriz a la que hayas calculado
		return PxQuat(m); // Cambia PxIdentity por m cuando la tengas definida (ver ejemplo arriba)
	}

	static PxQuat ejercicio2()
	{
		// TODO: angulos de Euler intrinsecos z-x-z equivalentes al ejercicio 1a.
		float z1 = 0.0f, x = PxPi / 6.0f, z2 = 0.0f; //Cambiar a los ángulos de rotación correspondientes
		// Aquí los cuaterniones se definen como pares de rotación (w, (nx,ny,nz)) como los vistos en clase.
		// Los ejes ya son los de la convencion Z-X-Z; PxQuat exige que el eje sea unitario incluso con angulo 0,
		// por eso no pueden ser (0,0,0).
		PxQuat qz1(z1, Vector3D(0.0f, 0.0f, 1.0f));
		PxQuat qx(x, Vector3D(1.0f, 0.0f, 0.0f));
		PxQuat qz2(z2, Vector3D(0.0f, 0.0f, 1.0f));
		// Si tenemos rotaciones intrínsecas z-x-z, la rotación final es qz1 * qx * qz2 (el orden de multiplicación es importante). 
		return qz1 * qx * qz2;
	}

	static PxQuat ejercicio3()
	{
		// TODO: eje y angulo de rotacion equivalentes al ejercicio 1a.
		return PxQuat(PxPi / 6.0f, Vector3D(1.0f, 0.0f, 0.0f)); //Cambiar PxIdentity por el cuaternion definido.
	}

	static PxQuat ejercicio4()
	{
		float a = PxPi / 12.0f;

		// TODO: cuaternion (calculado a mano con la formula del angulo mitad) equivalente al ejercicio 1a.
		// En este ejercicio construiremos el cuaternión usando directamente la definición de cuaternión.
		// PxQuat(q.x, q.y, q.z, cos(theta/2.0f))
		return PxQuat(PxSin(a), 0, 0, PxCos(a)); //Cambiar PxIdentity por el cuaternion definido.
	}

	static PxQuat ejercicio5()
	{
		float z1 = PxHalfPi, y = -PxPi / 6.0f, z2 = -PxHalfPi;

		PxQuat qz1(z1, Vector3D(0.0f, 0.0f, 1.0f));
		PxQuat qy(y, Vector3D(0.0f, 1.0f, 0.0f));
		PxQuat qz2(z2, Vector3D(0.0f, 0.0f, 1.0f));

		return qz1 * qy * qz2;
	}

	static PxQuat ejercicio6()
	{
		float a = PxHalfPi / 4;
		// TODO: cuaternion equivalente a la matriz de rotacion R del enunciado.
		// Una forma de hacerlo sería construir directamente un cuaternión con dicha matriz de rotación como en el ejercicio 1.
		// Sin embargo en este ejercicio el objetivo es calcular el cuaternión a mano y luego comprobarlo aquí.
		// PxQuat(q.x, q.y, q.z, cos(theta/2.0f))
		return PxQuat(0, 0, PxSin(a), PxCos(a)); //Cambiar PxIdentity por el cuaternion definido.
	}

	static PxQuat ejercicio7()
	{
		// TODO: matriz de rotacion extrinseca: 25 grados respecto al eje "y" seguido de 50 grados respecto al eje "x".
		// Viendo los apuntes una matriz de rotación extrínsica es equivalente a R' = R2*R1
		// Definir las matrices de rotación como el Ejercicio 1 y luego:
		// PxMat33 mTotal = m2 * m1; //Usar mTotal para construir el cuaternión final.
		float rad = (25.f / 360.f) * PxTwoPi;
		PxMat33 m1(Vector3D(PxCos(rad), 0.f, -PxSin(rad)), Vector3D(0.f, 1.f, 0.f), Vector3D(PxSin(rad), 0.f, PxCos(rad)));

		rad = (50.f / 360.f) * PxTwoPi;
		PxMat33 m2(Vector3D(1.f, 0.f, 0.f), Vector3D(0.f, PxCos(rad), PxSin(rad)), Vector3D(0.f, -PxSin(rad), PxCos(rad)));

		PxMat33 mTotal = m2 * m1;
		return PxQuat(mTotal);
	}

	static PxQuat ejercicio8()
	{
		// TODO: cuaternion que representa la misma rotacion que el ejercicio 7.

		float rad = (25.f / 360.f) * PxTwoPi;
		PxQuat q1(0, PxSin(rad/2.f), 0.f, PxCos(rad/2.f));

		rad = (50.f / 360.f) * PxTwoPi;
		PxQuat q2(PxSin(rad / 2.f), 0.f, 0.f, PxCos(rad / 2.f));

		PxQuat qTotal = q2 * q1;
		return PxQuat(qTotal);
	}

	static Vector3D ejercicio9_1()
	{
		// TODO: donde queda P=(10,20,30) tras rotarlo con el cuaternion Q=(0.98,0,0.22,0) del enunciado (w,x,y,z).
		// RESPUESTA: Q(0.98, 0, 0.22, 0) representa una rotación de una rotación respecto del eje Y de unos ~25 grados (He hecho el arcocoseno en la calculadora)
		// Para aplicarlo, multiplicamos el vector por la matriz de rotacion correspondiente (Podria usar el cuaternion directamente pero esto es como lo haria en la vida real)

		float a = (25.f / 360) * PxTwoPi;
		PxMat33 mRot(Vector3D(PxCos(a), 0.0f, -PxSin(a)), Vector3D(0.0f, 1.f, 0.f), Vector3D(PxSin(a), 0.f, PxCos(a)));
		return mRot * PxVec3(10.0f, 20.0f, 30.0f); // Aplicamos la matriz de rotacion al punto
	}

	static Vector3D ejercicio9_2()
	{
		// TODO: donde queda P=(0,0,0) tras la misma rotacion? Piensa por que pasa esto.
		// RESPUESTA: Las rotaciones se aplican desde el centro del sistema de referencia, en este caso (0, 0, 0). El punto esta rotando sobre sí mismo, que siendo un punto, no tiene sentido al no tener forma.
		// SOLUCION: La solución es realizar la rotación respecto a otro sistema de referencia. Si cambiamos el centro de la rotación ahora sí que veremos el punto rotar.
		return Vector3D(0.0f, 0.0f, 0.0f); //Devolver P rotado
	}

#pragma endregion


protected:
	void comprobarRotacion(int numero, int subindice, PxQuat respuesta, PxQuat esperado)
	{
		PxQuat r = respuesta.getNormalized();
		PxQuat e = esperado.getNormalized();
		bool correcto = fabsf(r.dot(e)) > 0.999f;

		// El ejercicio 1 muestra sus tres sub-casos (1a/1b/1c) a la vez, cada uno en su propio hueco por
		// subindice. Del 2 en adelante, todos usan el mismo punto: la escena se resetea entre teclas, asi que
		// no hace falta separarlos, y usar siempre el mismo sitio hace mas facil comparar.
		Vector3D base = (numero == 1) ? Vector3D(5.0f, 5.0f + subindice * 3.0f, 0.0f) : Vector3D(0.0f, 10.0f, 0.0f);
		physx::PxVec4 color = correcto ? physx::PxVec4(0.0f, 1.0f, 0.0f, 1.0f) : physx::PxVec4(1.0f, 0.0f, 0.0f, 1.0f);

		if (numero != 1)
		{
			crearFlecha(base, PxQuat(PxIdentity), physx::PxVec4(0.6f, 0.6f, 0.6f, 1.0f));
		}

		crearFlecha(base, r, color);

		if (!correcto)
		{
			crearFlecha(base, e, physx::PxVec4(0.0f, 0.0f, 1.0f, 0.35f));
		}
	}

	void comprobarPosicion(int numero, int subindice, Vector3D respuesta, Vector3D esperado)
	{
		bool correcto = (respuesta - esperado).magnitude() < 0.1f;
		physx::PxVec4 color = correcto ? physx::PxVec4(0.0f, 1.0f, 0.0f, 1.0f) : physx::PxVec4(1.0f, 0.0f, 0.0f, 1.0f);
		Vector3D offset(numero * 5.0f, 0.0f, subindice * 8.0f);

		PxRigidStatic* actor = Physics::get().createStaticRigidbody(PxTransform(respuesta + offset));
		PxShape* forma = Physics::get().createShape(PxSphereGeometry(0.5f), nullptr);
		actor->attachShape(*forma);
		_marcadores.push_back(new SolidoRigido(actor, color, "ejercicio"));

		if (!correcto)
		{
			PxRigidStatic* fantasma = Physics::get().createStaticRigidbody(PxTransform(esperado + offset));
			PxShape* formaFantasma = Physics::get().createShape(PxSphereGeometry(0.5f), nullptr);
			fantasma->attachShape(*formaFantasma);
			_marcadores.push_back(new SolidoRigido(fantasma, color, "esperado"));
		}
	}

	void crearFlecha(Vector3D pos, PxQuat orientacion, physx::PxVec4 color)
	{
		PxTransform poseVara(pos, orientacion.getNormalized());

		PxRigidStatic* vara = Physics::get().createStaticRigidbody(poseVara);
		PxShape* formaVara = Physics::get().createShape(PxBoxGeometry(0.15f, 0.15f, 1.5f), nullptr);
		vara->attachShape(*formaVara);
		_marcadores.push_back(new SolidoRigido(vara, color, "flecha"));

		PxTransform poseAleta = poseVara.transform(PxTransform(Vector3D(0.35f, 0.0f, 1.1f)));
		PxRigidStatic* aleta = Physics::get().createStaticRigidbody(poseAleta);
		PxShape* formaAleta = Physics::get().createShape(PxBoxGeometry(0.5f, 0.12f, 0.3f), nullptr);
		aleta->attachShape(*formaAleta);
		_marcadores.push_back(new SolidoRigido(aleta, color, "flecha_aleta"));
	}

	void limpiar()
	{
		for (auto m : _marcadores) delete m;
		_marcadores.clear();
	}

	bool _activa = true;
	std::vector<SolidoRigido*> _marcadores;
};
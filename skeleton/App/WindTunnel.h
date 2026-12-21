#pragma once
#include "../Framework/Render/Renderer.h"
#include "../Framework/Resources/ModelLibrary.h"
#include "Practica5/SistemaSolidoRigido.h"

class WindTunnel
{
public:
	WindTunnel(const physx::PxVec3& pos, const physx::PxVec3& wind) :
		sisSR(pos, 0.3),
		windDir(wind.getNormalized())
	{
		ModelLibrary::get().addModel("Assets/Caja.obj");
		Model& turbine = ModelLibrary::get().addModel("Assets/Ventilador.obj");

		sisSR.activarViento(true, wind);
		sisSR.activarGeneracion(true);
	}

	void update(float dt)
	{
		sisSR.update(dt);

		turbineRot = std::fmod(turbineRot + physx::PxTwoPi * dt, physx::PxTwoPi);
	}

	void render()
	{
		for (SolidoRigido* s : sisSR)
		{
			Renderer::get().renderMesh(ModelLibrary::get().getModel("Assets/Caja.obj"), s->getTransform(), { 1.f, 1.f, 1.f });
		}
		
		physx::PxTransform tr = physx::PxTransform(sisSR.getPosition() - physx::PxVec3{0, 0, 5})
			* physx::PxTransform(PxQuat(turbineRot, windDir))
			* physx::PxTransform(physx::PxShortestRotation({ 0, 0, 1 }, windDir));
		Renderer::get().renderMesh(ModelLibrary::get().getModel("Assets/Ventilador.obj"), tr, {1.f, 1.f, 1.f});
	}
	
private:
	SistemaSolidoRigido sisSR;
	float turbineRot = 0.f;
	physx::PxVec3 windDir;
};


#include "Physics.h"
#include <cassert>

physx::PxFilterFlags contactReportFilterShader(physx::PxFilterObjectAttributes attributes0, physx::PxFilterData filterData0,
	physx::PxFilterObjectAttributes attributes1, physx::PxFilterData filterData1,
	physx::PxPairFlags& pairFlags, const void* constantBlock, physx::PxU32 constantBlockSize)
{
	PX_UNUSED(attributes0);
	PX_UNUSED(attributes1);
	PX_UNUSED(filterData0);
	PX_UNUSED(filterData1);
	PX_UNUSED(constantBlockSize);
	PX_UNUSED(constantBlock);

	// all initial and persisting reports for everything, with per-point data
	pairFlags = physx::PxPairFlag::eSOLVE_CONTACT | physx::PxPairFlag::eDETECT_DISCRETE_CONTACT
		| physx::PxPairFlag::eNOTIFY_TOUCH_FOUND
		//| physx::PxPairFlag::eNOTIFY_TOUCH_PERSISTS (comentado para que solo detecte colisiones entre solidos 1 vez
		| physx::PxPairFlag::eNOTIFY_CONTACT_POINTS;
	return physx::PxFilterFlag::eDEFAULT;
}

Physics::Physics()
{
	foundation = PxCreateFoundation(PX_PHYSICS_VERSION, allocator, errorCallback);

	if (!foundation)
	{
		std::cerr << "PxCreateFoundation failed!" << std::endl;
		exit(1);
	}

	pvd = PxCreatePvd(*foundation);
	PxPvdTransport* transport = PxDefaultPvdSocketTransportCreate(PVD_HOST, 5425, 10);

	if (transport)
	{
		pvd->connect(*transport, PxPvdInstrumentationFlag::eALL);
	}


	physics = PxCreatePhysics(PX_PHYSICS_VERSION, *foundation, PxTolerancesScale(), true, pvd);

	if (!physics)
	{
		std::cerr << "PxCreatePhysics failed!" << std::endl;
		exit(1);
	}

	PxCookingParams params(physics->getTolerancesScale());
	cooking = PxCreateCooking(PX_PHYSICS_VERSION, *foundation, params);
	if (!cooking)
	{
		std::cerr << "PxCreateCooking failed!" << std::endl;
		exit(1);
	}

	PxInitExtensions(*physics, pvd);

	material = physics->createMaterial(0.5f, 0.5f, 0.6f);

	restartScene();
}

// Add custom code to the begining of the function

Physics::~Physics()
{
	registeredCollisionCallbacks.clear();

	// Clean scene and dispatcher first to avoid memory leaks
	if (scene)
	{
		scene->release();
		scene = nullptr;
	}
	if (dispatcher)
	{
		dispatcher->release();
		dispatcher = nullptr;
	}

	//Clean extensions before releasing physics
	PxCloseExtensions();

	// Clean material and physics
	if (material)
	{
		material->release();
		material = nullptr;
	}
	if (physics)
	{
		physics->release();
		physics = nullptr;
	}

	// Clean PVD and transport
	if (pvd)
	{
		PxPvdTransport* transport = pvd->getTransport();
		pvd->release();
		pvd = nullptr;
		if (transport)
		{
			transport->release();
		}
	}

	// Clean foundation
	if (foundation)
	{
		foundation->release();
		foundation = nullptr;
	}
}

void Physics::stepPhysics(double dt)
{
	if (!scene) return;

	// simulate() arranca la simulación de forma asíncrona en el hilo de físicas
	scene->simulate(static_cast<PxReal>(dt));

	// fetchResults(true) bloquea el hilo de renderizado hasta que la física termine.
	// En prácticas avanzadas es vital para que el renderizado no lea datos corruptos.
	scene->fetchResults(true);
}

void Physics::restartScene()
{
	registeredCollisionCallbacks.clear();

	if(scene) scene->release();
	
	PxSceneDesc sceneDesc(physics->getTolerancesScale());
	sceneDesc.gravity = PxVec3(0.0f, -9.8f, 0.0f);

	dispatcher = PxDefaultCpuDispatcherCreate(2);
	sceneDesc.cpuDispatcher = dispatcher;

	sceneDesc.filterShader = contactReportFilterShader;
	sceneDesc.simulationEventCallback = this;

	scene = physics->createScene(sceneDesc);
}

physx::PxRigidDynamic* Physics::createDynamicRigidbody(const physx::PxTransform& transform)
{
	PxRigidDynamic* dyn = physics->createRigidDynamic(transform);
	scene->addActor(*dyn);
	return dyn;
}

physx::PxRigidStatic* Physics::createStaticRigidbody(const physx::PxTransform& transform)
{
	PxRigidStatic* sta = physics->createRigidStatic(transform);
	scene->addActor(*sta);
	return sta;
}

physx::PxShape* Physics::createShape(const physx::PxGeometry& geom, physx::PxMaterial* mat)
{
	if (!mat)
	{
		mat = physics->createMaterial(0.5, 0.5, 0.5);
	}

	return physics->createShape(geom, *mat);
}

physx::PxMaterial* Physics::createMaterial(float staticFriction, float dynamicFriction, float restitution)
{
	return physics->createMaterial(staticFriction, dynamicFriction, restitution);
}

physx::PxTriangleMesh* Physics::cookMesh(const Model& model, const std::string& meshName)
{
	auto& verts = model.getMesh(meshName);
	const physx::PxU32 vertexCount = static_cast<physx::PxU32>(verts.size() / 8);
	const physx::PxU32 indicesCount = vertexCount;

	std::vector<physx::PxU32> indices(vertexCount);
	for (physx::PxU32 i = 0; i < indicesCount; ++i) indices[i] = i;
	
	PxTriangleMeshDesc meshDesc;
	meshDesc.points.count = vertexCount;
	meshDesc.points.stride = sizeof(float) * 8;
	meshDesc.points.data = verts.data();

	meshDesc.triangles.count = vertexCount / 3;
	meshDesc.triangles.stride = 3 * sizeof(physx::PxU32);
	meshDesc.triangles.data = indices.data();

	PxDefaultMemoryOutputStream writeBuffer;
	PxTriangleMeshCookingResult::Enum result;
	bool status = cooking->cookTriangleMesh(meshDesc, writeBuffer, &result);
	if (!status)
		return NULL;

	PxDefaultMemoryInputData readBuffer(writeBuffer.getData(), writeBuffer.getSize());
	return physics->createTriangleMesh(readBuffer);
}

bool Physics::raycast(const physx::PxVec3& origin, const physx::PxVec3& dir, float maxDistance, physx::PxRaycastBuffer& hitData)
{
	return scene->raycast(origin, dir, maxDistance, hitData);
}

void Physics::addActorCollisionListener(physx::PxActor* actor, CollisionCallback callback)
{
	registeredCollisionCallbacks[actor].push_back(callback);
}

void Physics::onContact(const physx::PxContactPairHeader& pairHeader, const physx::PxContactPair* pairs, physx::PxU32 nbPairs)
{
	PX_UNUSED(pairs);
	PX_UNUSED(nbPairs);
	physx::PxActor* actor1 = pairHeader.actors[0];
	physx::PxActor* actor2 = pairHeader.actors[1];

	PxContactPairPoint contactPoint;
	pairs->extractContacts(&contactPoint, 1);

	if (registeredCollisionCallbacks.count(actor1))
	{
		for (CollisionCallback f : registeredCollisionCallbacks[actor1])
		{
			f(actor2, contactPoint.position);
		}
	}

	if (registeredCollisionCallbacks.count(actor2))
	{
		for (CollisionCallback f : registeredCollisionCallbacks[actor2])
		{
			f(actor1, contactPoint.position);
		}
	}
}
#pragma once

#include "../Framework/ResourceLoader/Model.h"

struct SceneObstacle
{
	Model& model;
	physx::PxRigidActor* actor;
};

class Map {
public:
	Map(float scale = 1.f) :
        scale(scale)
    {
        physx::PxMaterial* floorMat = Physics::get().createMaterial(0.2, 0.2, 0.2);

        physx::PxTransform nextRoadPos({ 0.f, 0.f, 0.f });

        // Escenario
        Model& roadStraightModel = ModelLibrary::get().addModel("Assets/roadStraight.obj");
        Model& roadRampModel = ModelLibrary::get().addModel("Assets/roadRampLongWall.obj");
        Model& roadBumpModel = ModelLibrary::get().addModel("Assets/roadBump.obj");
        Model& roadCornerSmallModel = ModelLibrary::get().addModel("Assets/roadCornerSmall.obj");
        Model& roadCornerLargeModel = ModelLibrary::get().addModel("Assets/roadCornerLarge.obj");

        for (int i = 0; i < 30; ++i) {
            switch (rand() % 10) {
            case 1:
            {
                createRoad(floorMat, roadBumpModel, "roadBump", nextRoadPos);
                float roadLength = roadBumpModel.getBoundingBox().z * scale;
                nextRoadPos = nextRoadPos * physx::PxTransform({ 0.f, 0.f, roadLength });
                break;
            }
            case 5:
            {
                createRoad(floorMat, roadCornerSmallModel, "roadCornerSmall", nextRoadPos);
                float roadWidth = roadCornerSmallModel.getBoundingBox().x * scale;
                float roadLength = roadCornerSmallModel.getBoundingBox().z * scale;
                nextRoadPos = nextRoadPos * physx::PxTransform({ -roadWidth, 0.f, roadLength }, physx::PxQuat(-physx::PxPiDivTwo, {0.f, 1.f, 0.f}));
                break;
            }
            default:
            {
                createRoad(floorMat, roadStraightModel, "roadStraight", nextRoadPos);
                float roadLength = roadStraightModel.getBoundingBox().z * scale;
                nextRoadPos = nextRoadPos * physx::PxTransform({ 0.f, 0.f, roadLength });
                break;
            }
            }
        }
	}

    void render()
    {
        for (auto obst : escenario)
            Renderer::get().renderMesh(obst.model, obst.actor->getGlobalPose(), { scale, scale, scale }, { 1.f, 1.f, 1.f, 1.f });
    }

private:
    void createRoad(physx::PxMaterial* mat, Model& model, const std::string& meshName, const physx::PxTransform& pose) {
        physx::PxRigidStatic* body = Physics::get().createStaticRigidbody(pose);
        physx::PxShape* collisionShape;
        physx::PxTriangleMeshGeometry triGeom;
        triGeom.triangleMesh = Physics::get().cookMesh(model, meshName);
        triGeom.scale = physx::PxMeshScale(scale);
        collisionShape = Physics::get().createShape(triGeom, mat);
        collisionShape->setFlag(physx::PxShapeFlag::eSCENE_QUERY_SHAPE, true);
        body->attachShape(*collisionShape);
        collisionShape->release();
        escenario.push_back({ model, body });
    }

	std::vector<SceneObstacle> escenario;
    float scale;
};
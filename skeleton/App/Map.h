#pragma once

#include "../Framework/ResourceLoader/Model.h"
#include <time.h>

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
        Model& roadBumpModel = ModelLibrary::get().addModel("Assets/roadBump.obj");
        Model& roadRampModel = ModelLibrary::get().addModel("Assets/roadRamp.obj");
        Model& roadRampLongCurvedModel = ModelLibrary::get().addModel("Assets/roadRampLongCurved.obj");
        Model& roadCornerSmallModel = ModelLibrary::get().addModel("Assets/roadCornerSmall.obj");
        Model& roadCornerLargeModel = ModelLibrary::get().addModel("Assets/roadCornerLarge.obj");
        Model& roadCurvedModel = ModelLibrary::get().addModel("Assets/roadCurved.obj");

        unsigned int t = time(NULL);
        srand(t);
        for (int i = 0; i < 30; ++i) {
            switch (rand() % 10) {
             
            case 0:
            {
                createRoad(floorMat, roadBumpModel, "roadBump", nextRoadPos);
                float roadLength = roadBumpModel.getBoundingBox().z * scale;
                nextRoadPos = nextRoadPos * physx::PxTransform({ 0.f, 0.f, roadLength });
                break;
            }
            case 1:
            {
                createRoad(floorMat, roadCurvedModel, "roadCurved", nextRoadPos);
                float roadLength = roadCurvedModel.getBoundingBox().z * scale;
                float roadWidth = roadCurvedModel.getBoundingBox().x * scale;
                nextRoadPos = nextRoadPos * physx::PxTransform({ roadWidth/2, 0.f, roadLength });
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
            case 6:
            {
                float roadWidth = roadCornerSmallModel.getBoundingBox().x * scale;
                float roadLength = roadCornerSmallModel.getBoundingBox().z * scale;
                nextRoadPos = nextRoadPos * physx::PxTransform({0, 0, roadLength}, physx::PxQuat(-physx::PxPiDivTwo, {0, 1, 0}));
                createRoad(floorMat, roadCornerSmallModel, "roadCornerSmall", nextRoadPos);
                nextRoadPos = nextRoadPos * physx::PxTransform({ -roadWidth, 0, 0}, physx::PxQuat(physx::PxPi, { 0, 1, 0 }));
                break;
            }
            case 7:
            {
                createRoad(floorMat, roadCornerLargeModel, "roadCornerLarge", nextRoadPos);
                float roadWidth = roadCornerLargeModel.getBoundingBox().x * scale;
                float roadLength = roadCornerLargeModel.getBoundingBox().z * scale;
                nextRoadPos = nextRoadPos * physx::PxTransform({ -roadWidth, 0.f, roadLength }, physx::PxQuat(-physx::PxPiDivTwo, { 0.f, 1.f, 0.f }));
                break;
            }
            case 8:
            {
                float roadWidth = roadCornerLargeModel.getBoundingBox().x * scale;
                float roadLength = roadCornerLargeModel.getBoundingBox().z * scale;
                nextRoadPos = nextRoadPos * physx::PxTransform({ roadWidth/2, 0, roadLength }, physx::PxQuat(-physx::PxPiDivTwo, { 0, 1, 0 }));
                createRoad(floorMat, roadCornerLargeModel, "roadCornerLarge", nextRoadPos);
                nextRoadPos = nextRoadPos * physx::PxTransform({ -roadWidth/2, 0, 0}, physx::PxQuat(physx::PxPi, { 0, 1, 0 }));
                break;
            }
            case 9: 
            {
                createRoad(floorMat, roadRampLongCurvedModel, "roadRampLongCurved", nextRoadPos);
                float roadLength = roadRampLongCurvedModel.getBoundingBox().z * scale;
                float roadWidth = roadRampLongCurvedModel.getBoundingBox().x * scale;
                nextRoadPos = nextRoadPos * physx::PxTransform({ -roadWidth, 0.f, 2*roadLength});

                nextRoadPos = nextRoadPos * physx::PxTransform(PxQuat(PxPi, { 0, 1, 0 }));
                createRoad(floorMat, roadRampLongCurvedModel, "roadRampLongCurved", nextRoadPos);
                roadLength = roadRampLongCurvedModel.getBoundingBox().z * scale;
                roadWidth = roadRampLongCurvedModel.getBoundingBox().x * scale;
                nextRoadPos = nextRoadPos * physx::PxTransform({-roadWidth, 0, 0}, PxQuat(PxPi, { 0, 1, 0 }));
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
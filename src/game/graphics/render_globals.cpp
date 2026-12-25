// Variables that several files of the renderer share.
#include "game/functions.h"
#include "game/camera.h"
#include "game/gfx.h"
#include "game/light.h"
#include "game/particle.h"
#include "game/scene.h"

extern "C" {
Mtx44 gIdentityMatrix;
static Mtx44 unusedMatrix;
Mtx44 gViewMatrix;                      // world to camera
Mtx44 gCameraToWorld;
Mtx44 gInstanceToView;
static Mtx44 unusedMatrix2;
Mtx33 kQuarterTurnY;                    // rotation by 90 degrees about y
Vec3f gFrustumCorners[8];               // scratch for the corners of a frustum or a box
Vec3f kZeroVector;
Vec3f kUpVector;
static Vec3f unusedVector, unusedVector2;
Sphere gParticleBounds;

RenderStats gRenderStats;
FrameHook gFrameHooks[kFrameHook_Count];
RenderSettings gRenderSettings;
ShadowMgr gShadowMgr;

U32 gHwLightMask;
F32 gBillboardYaw;                      // turns the x axis to the camera, about y
}

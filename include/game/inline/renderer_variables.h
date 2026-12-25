#ifndef GAME_INLINE_RENDERER_VARIABLES_H
#define GAME_INLINE_RENDERER_VARIABLES_H
// The variables of the unit models that have no constructor. The compiler writes them in the order of their first declarations, not of
// their definitions, so this comes before all other headers.
#include "port/types.h"

struct RenderStats;
struct FrameHook;
struct RenderSettings;
class ShadowMgr;
struct Database;
struct DBFileMgr;
struct OscillatorPool;
struct WindMgr;
struct MatrixPool;
struct FrustumPool;
struct InstancePool;
struct ParticleHideBox;
struct ReflectionMgr;
struct EffectHandleMgr;
struct SwooshMgr;
struct ts_NativeTable;
struct Frustum;
struct DatabaseTable;

extern "C" {
extern RenderStats gRenderStats;
extern FrameHook gFrameHooks[];
extern RenderSettings gRenderSettings;
extern ShadowMgr gShadowMgr;
extern Database gDatabase;
extern DBFileMgr gDBFileMgr;
extern OscillatorPool gOscillatorPool;
extern WindMgr gWindMgr;
extern MatrixPool gMatrixPool;
extern FrustumPool gFrustumPool;
extern InstancePool gInstancePool;
extern GP(ParticleHideBox) gParticleHideBoxes[];
extern ReflectionMgr gReflectionMgr;
extern EffectHandleMgr gScreenQuads;
extern SwooshMgr gSwooshMgr;
extern ts_NativeTable gNativeTable;

extern U32 gHwLightMask;
extern F32 gBillboardYaw;
extern GP(Frustum) gCurrentFrustum;
extern S32 gUnusedAfterFrustum;
extern S32 gSwapDatabase;
extern U32 gLitMask;
extern GP(Frustum) gTreeFrustum;
extern S32 gUnusedAfterTreeFrustum;
extern GP(char) gSceneTreeBase;
extern GP(DatabaseTable) gSceneTreeInstances;
}

#endif

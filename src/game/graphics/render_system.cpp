// The render system as a whole: its pool sizes, start-up, reset between levels, shutdown and the update of each frame.
#include "game/functions.h"
#include "game/gfx.h"
#include "game/sound.h"

enum RenderSystemState {
    kRenderSystemRunning = 0x87654321,
    kRenderSystemStopped = 0x12345678
};

// Sizes of the pools, read by RenderSystem__Initialize. The engine sets most of them before the start.
struct RenderSystemConfig {
    S32 scenes;                     // 0x00
    S32 sceneNodes;                 // 0x04
    S32 shadows;                    // 0x08
    S32 reflections;                // 0x0C
    S32 lights;                     // 0x10
    S32 effectHandles;              // 0x14
    S32 particles;                  // 0x18
    S32 emitters;                   // 0x1C
    S32 particleSpawnRequests;      // 0x20
    S32 oscillators;                // 0x24
    S32 forces;                     // 0x28
    S32 attachers;                  // 0x2C
    S32 swooshStreaks;              // 0x30
    S32 swooshGenerators;           // 0x34
    S32 matrices;                   // 0x38
    S32 frustums;                   // 0x3C
    S32 attacherInstances;          // 0x40
    S32 chunkHandlers;              // 0x44
    S32 databaseObjects;            // 0x48
    S32 databaseRecords;            // 0x4C
    S32 textures;                   // 0x50
    S32 state;                      // 0x54, RenderSystemState
};
SIZE_CHECK(RenderSystemConfig, 0x58);
OFFSET_CHECK(RenderSystemConfig, matrices, 0x38);

extern "C" {
RenderSystemConfig gRenderSystemConfig = {
    2, 100, 10, 10, 16, 400, 500, 50, 128, 0, 0, 0, 100, 10, 100, 16, 0, 10, 80, 100, 16, kRenderSystemStopped
};

// Sets the constant matrices and vectors and starts the subsystems. 0 if the runtime or the graphics fail.
int RenderSystem__Initialize() {
    RenderSystemConfig* config = &gRenderSystemConfig;
    config->state = kRenderSystemRunning;
    gIdentityMatrix.SetIdentity();
    kQuarterTurnY.SetRotY(Rad(90.0f));
    kZeroVector.Set(0.0f, 0.0f, 0.0f);
    kUpVector.Set(0.0f, 1.0f, 0.0f);
    if (!App__InitializeRuntime()) return 0;
    if (!Gfx__Initialize()) return 0;
    RenderSettings__SetDefaults();
    TextureMgr__Init(config->textures);
    SceneMgr__Initialize(config->scenes, config->sceneNodes);
    ShadowMgr__Initialize(config->shadows);
    ReflectionMgr__Init(config->reflections);
    EffectHandle__InitializeSystem(config->effectHandles);
    ParticleMgr__Initialize(config->particles, config->emitters, config->particleSpawnRequests);
    SceneLights__Initialize(config->lights);
    OscillatorPool__Initialize(config->oscillators);
    WindMgr__Initialize(config->forces);
    DBFileMgr__Initialize(config->chunkHandlers);
    Database__Initialize(config->databaseObjects, config->databaseRecords);
    AttacherMgr__Initialize(config->attachers);
    SwooshStreak__InitializeSystem(config->swooshStreaks, config->swooshGenerators);
    MatrixPool__Initialize(config->matrices);
    FrustumPool__Initialize(config->frustums);
    InstancePool__Initialize(config->attacherInstances);
    return 1;
}

// Empties the subsystems before another game mode starts. Persistent databases stay loaded.
void RenderSystem__Reset() {
    AttacherMgr__Reset();
    SwooshStreak__ResetSystem();
    ParticleMgr__Reset();
    DBFileMgr__UnloadAll(0);
    ShadowMgr__Reset();
    TextureMgr__UnloadAll(0);
    RenderSettings__Reset();
    ReflectionMgr__Reset();
    SceneMgr__Reset();
    EffectHandle__ResetSystem();
    SceneLights__Reset();
    WindMgr__Reset();
    App__ResetRuntime();
    MatrixPool__Reset();
    FrustumPool__Reset();
    InstancePool__Reset();
    Database__ResetQueries();
    if (gSoundDriver) gSoundDriver->SetReverbEnvironment(0, 0.0f);
    Gfx__EndFrame(0);
    Gfx__EndFrame(0);
    App__HasMemoryHeaps();
    TextureMgr__CreateDefaults();
}

// Shuts the subsystems and the runtime down.
void RenderSystem__Shutdown() {
    gRenderSystemConfig.state = kRenderSystemStopped;
    AttacherMgr__Shutdown();
    ParticleMgr__Shutdown();
    SwooshStreak__ShutdownSystem();
    DBFileMgr__Shutdown();
    TextureMgr__Shutdown();
    RenderSettings__Shutdown();
    ReflectionMgr__Shutdown();
    SceneMgr__Shutdown();
    ShadowMgr__Shutdown();
    EffectHandle__ShutdownSystem();
    SceneLights__Shutdown();
    WindMgr__Shutdown();
    MatrixPool__Shutdown();
    FrustumPool__Shutdown();
    InstancePool__Shutdown();
    Database__Shutdown();
    Gfx__MarkStopped(1);
    App__ShutdownRuntime();
}

// Update of a frame: time, attachers, forces, swooshes, particles, oscillators and animated textures.
void RenderSystem__Update() {
    Timer__UpdateFrameDelta();
    Attacher__UpdateAll();
    WindMgr__Update();
    SwooshStreak__AdvanceAll();
    ParticleMgr__Update();
    OscillatorPool__Update();
    TextureMgr__UpdateAnimations();
}

// Setters of the pool sizes; they take effect at the start.
void RenderSystem__SetSceneCount(int count) { gRenderSystemConfig.scenes = count; }
void RenderSystem__SetSceneNodeCount(int count) { gRenderSystemConfig.sceneNodes = count; }
void RenderSystem__SetEffectHandleCount(int count) { gRenderSystemConfig.effectHandles = count; }
void RenderSystem__SetParticleCount(int count) { gRenderSystemConfig.particles = count; }
void RenderSystem__SetEmitterCount(int count) { gRenderSystemConfig.emitters = count; }
void RenderSystem__SetForceCount(int count) { gRenderSystemConfig.forces = count; }
void RenderSystem__SetAttacherCount(int count) { gRenderSystemConfig.attachers = count; }
void RenderSystem__SetSwooshStreakCount(int count) { gRenderSystemConfig.swooshStreaks = count; }
void RenderSystem__SetSwooshGeneratorCount(int count) { gRenderSystemConfig.swooshGenerators = count; }
void RenderSystem__SetDatabaseObjectCount(int count) { gRenderSystemConfig.databaseObjects = count; }
void RenderSystem__SetDatabaseRecordCount(int count) { gRenderSystemConfig.databaseRecords = count; }
void RenderSystem__SetTextureCount(int count) { gRenderSystemConfig.textures = count; }
void RenderSystem__SetMatrixCount(int count) { gRenderSystemConfig.matrices = count; }
void RenderSystem__SetFrustumCount(int count) { gRenderSystemConfig.frustums = count; }
void RenderSystem__SetAttacherInstanceCount(int count) { gRenderSystemConfig.attacherInstances = count; }
void RenderSystem__SetChunkHandlerCount(int count) { gRenderSystemConfig.chunkHandlers = count; }
}

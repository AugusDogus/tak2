// The render system as a whole: its pool sizes, start-up, reset between levels, shutdown and the update of each frame.
#define OWNS_802720D4
#include "game/functions.h"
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
    S32 views;                      // 0x3C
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
extern RenderSystemConfig lbl_803A8C78;
extern Mtx44 lbl_803D5F38;          // identity
extern Mtx33 lbl_803D60B8;          // rotation by 90 degrees about y
extern Vec3f lbl_803D613C;          // origin
extern Vec3f lbl_803D6148;          // up
void Database__Initialize(int objects, int records);
void Database__ResetQueries();

// Sets the constant matrices and vectors and starts the subsystems. 0 if the runtime or the graphics fail.
int RenderSystem__Initialize() {
    RenderSystemConfig* config = &lbl_803A8C78;
    config->state = kRenderSystemRunning;
    lbl_803D5F38.SetIdentity();
    lbl_803D60B8.SetRotY(Rad(90.0f));
    lbl_803D613C.Set(0.0f, 0.0f, 0.0f);
    lbl_803D6148.Set(0.0f, 1.0f, 0.0f);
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
    FrustumPool__Initialize(config->views);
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
    if (lbl_80405794) lbl_80405794->SetReverbEnvironment(0, 0.0f);
    gfxFifoHangCheck(0);
    gfxFifoHangCheck(0);
    App__HasMemoryHeaps();
    TextureMgr__CreateDefaults();
}

// Shuts the subsystems and the runtime down.
void RenderSystem__Shutdown() {
    lbl_803A8C78.state = kRenderSystemStopped;
    AttacherMgr__Shutdown();
    ParticleMgr__Shutdown();
    SwooshStreak__ShutdownSystem();
    DBFileMgr__Shutdown();
    TextureMgr__Shutdown();
    fn_80299100();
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
void RenderSystem__SetSceneCount(int count) { lbl_803A8C78.scenes = count; }
void RenderSystem__SetSceneNodeCount(int count) { lbl_803A8C78.sceneNodes = count; }
void RenderSystem__SetEffectHandleCount(int count) { lbl_803A8C78.effectHandles = count; }
void RenderSystem__SetParticleCount(int count) { lbl_803A8C78.particles = count; }
void RenderSystem__SetEmitterCount(int count) { lbl_803A8C78.emitters = count; }
void RenderSystem__SetForceCount(int count) { lbl_803A8C78.forces = count; }
void RenderSystem__SetAttacherCount(int count) { lbl_803A8C78.attachers = count; }
void RenderSystem__SetSwooshStreakCount(int count) { lbl_803A8C78.swooshStreaks = count; }
void RenderSystem__SetSwooshGeneratorCount(int count) { lbl_803A8C78.swooshGenerators = count; }
void RenderSystem__SetDatabaseObjectCount(int count) { lbl_803A8C78.databaseObjects = count; }
void RenderSystem__SetDatabaseRecordCount(int count) { lbl_803A8C78.databaseRecords = count; }
void RenderSystem__SetTextureCount(int count) { lbl_803A8C78.textures = count; }
void RenderSystem__SetMatrixCount(int count) { lbl_803A8C78.matrices = count; }
void RenderSystem__SetViewCount(int count) { lbl_803A8C78.views = count; }
void RenderSystem__SetAttacherInstanceCount(int count) { lbl_803A8C78.attacherInstances = count; }
void RenderSystem__SetChunkHandlerCount(int count) { lbl_803A8C78.chunkHandlers = count; }
}

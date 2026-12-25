// The render system as a whole: its pool sizes, start-up, reset between levels, shutdown and the update of each frame.
#define OWNS_802720D4
#include "game/functions.h"
#include "game/sound.h"

enum RenderSystemState {
    kRenderSystemRunning = 0x87654321,
    kRenderSystemStopped = 0x12345678
};

// Sizes of the pools, read by fn_80272128. The engine sets most of them before the start.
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
void fn_80272D24(int objects, int records);
void fn_80272DEC();

// Sets the constant matrices and vectors and starts the subsystems. 0 if the runtime or the graphics fail.
int fn_80272128() {
    RenderSystemConfig* config = &lbl_803A8C78;
    config->state = kRenderSystemRunning;
    lbl_803D5F38.SetIdentity();
    lbl_803D60B8.SetRotY(Rad(90.0f));
    lbl_803D613C.Set(0.0f, 0.0f, 0.0f);
    lbl_803D6148.Set(0.0f, 1.0f, 0.0f);
    if (!App__InitializeRuntime()) return 0;
    if (!Gfx__Initialize()) return 0;
    fn_8029901C();
    fn_802B7678(config->textures);
    fn_8029A404(config->scenes, config->sceneNodes);
    fn_8029D2E8(config->shadows);
    fn_80298354(config->reflections);
    EffectHandle__InitializeSystem(config->effectHandles);
    fn_8028C19C(config->particles, config->emitters, config->particleSpawnRequests);
    SceneLights__Initialize(config->lights);
    OscillatorPool__Initialize(config->oscillators);
    WindMgr__Initialize(config->forces);
    DBFileMgr__Initialize(config->chunkHandlers);
    fn_80272D24(config->databaseObjects, config->databaseRecords);
    fn_80284200(config->attachers);
    fn_802A0504(config->swooshStreaks, config->swooshGenerators);
    MatrixPool__Initialize(config->matrices);
    fn_8028BA6C(config->views);
    fn_8028BC3C(config->attacherInstances);
    return 1;
}

// Empties the subsystems before another game mode starts. Persistent databases stay loaded.
void fn_80272310() {
    fn_802842C8();
    SwooshStreak__ResetSystem();
    fn_8028C4E8();
    DBFileMgr__UnloadAll(0);
    ShadowMgr__Reset();
    TextureMgr__UnloadAll(0);
    fn_802990C8();
    ReflectionMgr__Reset();
    fn_8029A510();
    EffectHandle__ResetSystem();
    fn_8028AAE8();
    WindMgr__Reset();
    fn_801B8800();
    fn_8028B920();
    fn_8028BAF8();
    fn_8028BDF4();
    fn_80272DEC();
    if (lbl_80405794) lbl_80405794->SetReverbEnvironment(0, 0.0f);
    gfxFifoHangCheck(0);
    gfxFifoHangCheck(0);
    App__HasMemoryHeaps();
    fn_802B7720();
}

// Shuts the subsystems and the runtime down.
void fn_802723C0() {
    lbl_803A8C78.state = kRenderSystemStopped;
    fn_8028430C();
    fn_8028C644();
    fn_802A0880();
    fn_80273990();
    fn_802B77B8();
    fn_80299100();
    fn_80298450();
    fn_8029A6A0();
    ShadowMgr__Shutdown();
    EffectHandle__ShutdownSystem();
    fn_8028AB48();
    WindMgr__Shutdown();
    fn_8028B970();
    fn_8028BB48();
    fn_8028BE44();
    Database__Shutdown();
    fn_802B3F00(1);
    App__ShutdownRuntime();
}

// Update of a frame: time, attachers, forces, swooshes, particles, oscillators and animated textures.
void fn_80272438() {
    Timer__UpdateFrameDelta();
    fn_80284508();
    fn_8028901C();
    fn_802A1544();
    fn_8028DC5C();
    fn_802878B4();
    TextureMgr__UpdateAnimations();
}

// Setters of the pool sizes; they take effect at the start.
void fn_80272470(int count) { lbl_803A8C78.scenes = count; }
void fn_8027247C(int count) { lbl_803A8C78.sceneNodes = count; }
void fn_80272488(int count) { lbl_803A8C78.effectHandles = count; }
void fn_80272494(int count) { lbl_803A8C78.particles = count; }
void fn_802724A0(int count) { lbl_803A8C78.emitters = count; }
void fn_802724AC(int count) { lbl_803A8C78.forces = count; }
void fn_802724B8(int count) { lbl_803A8C78.attachers = count; }
void fn_802724C4(int count) { lbl_803A8C78.swooshStreaks = count; }
void fn_802724D0(int count) { lbl_803A8C78.swooshGenerators = count; }
void fn_802724DC(int count) { lbl_803A8C78.databaseObjects = count; }
void fn_802724E8(int count) { lbl_803A8C78.databaseRecords = count; }
void fn_802724F4(int count) { lbl_803A8C78.textures = count; }
void fn_80272500(int count) { lbl_803A8C78.matrices = count; }
void fn_8027250C(int count) { lbl_803A8C78.views = count; }
void fn_80272518(int count) { lbl_803A8C78.attacherInstances = count; }
void fn_80272524(int count) { lbl_803A8C78.chunkHandlers = count; }
}

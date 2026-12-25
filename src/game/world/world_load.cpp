// CWorld, a running level: construction, destruction and loading, the split of the screen, player control and the update of
// the menus.
#define OWNS_80064218
#include "game/functions.h"
#include "game/actor_mgr.h"
#include "game/avatar.h"
#include "game/effect.h"
#include "game/engine.h"
#include "game/level.h"
#include "game/light.h"
#include "game/offset.h"
#include "game/variables.h"
#include "game/water.h"
#include "game/world.h"

// Name of an event for the scripts.
struct EventNameEntry {
    GP(char) name;
    S32 id;
};

extern "C" {
extern char lbl_80373740[];                 // vtable of AppState
extern char lbl_8036E688[];                 // vtables of CWorld: as AppState
extern char lbl_8036E668[];                 // and as EventHandler
extern char lbl_80373600[];                 // vtable of ActorInterface
extern char lbl_80381108[];                 // vtable of SurfaceMap
extern char lbl_80345390[];                 // vtable of Camera
extern char lbl_8037F5E8[];                 // vtable of CameraStack
extern S32 gVirtualPool[];                  // heap in virtual memory
extern GP(void) gShadows;                   // the shadows of the actors
extern char lbl_803E0300[];                 // a record of gSurfaceMaterials
extern char lbl_803E0370[];                 // shake of the screen
extern EventNameEntry lbl_8039AA98[];       // SpawnGremlin, Go, Stop, NewState, Activate, Deactivate; ends with a null name
extern S32 lbl_80404EE4;                    // either of these two skips the title screen
extern S32 lbl_80404EE8;
extern S32 lbl_80405684;                    // 1 while a level is loaded or removed, never read
extern S32 lbl_804058C8;                    // 0 while a level loads: new texture animations are off
// Events of the actors, 0 for none.
extern S32 lbl_804056E8;                    // an actor landed, sent to itself
extern S32 lbl_804056EC;                    // a CSimple is destroyed, sent to itself
extern S32 lbl_804056F0;
extern S32 lbl_804056F4;
extern S32 lbl_804056F8;
extern S32 lbl_804056FC;
extern S32 lbl_80405700;                    // a protagonist stepped onto a CSimple
extern S32 lbl_80405704;                    // and left it
extern S32 lbl_80405708;                    // added to CActor::deathEvents of a mount
extern S32 lbl_8040570C;                    // mask for the comparison with the next one
extern S32 lbl_8040576C;                    // an actor is removed: CSimple::ignoredActor is cleared

// Bind a value to a console variable. These calls do not set the limits, which are the last arguments.
int RegisterVec3(CConsole* console, char* context, char* name, Vec3f* value, int, int, int, int) asm("VarVector__Create");
int RegisterFloat(CConsole* console, char* context, char* name, F32* value, int, int, int, int) asm("VarRealUnit__CreateWithUnit");

void CWorld__LoadStartPositions(CWorld* self);
void CWorld__SetPlayerControl(CWorld* self, int enable);
}

// CWorld::updateActors and updateCameras as an array.
struct UpdateSwitches {
    char unk_000[0x394];
    S32 on[2];
};

inline void* operator new(unsigned, void* p) { return p; }

// WorldLighting with the constructor and the destructor that the header does not declare.
struct Lighting : WorldLighting {
    Lighting() asm("WorldLighting__Construct");
    ~Lighting() {}
};
// CCameraMgr with its destructor, which only destroys the camera stack.
struct CameraMgrRest {
    char unk_00[0x7C];
    void* stackVtable;
    char unk_80[0x60];
    ~CameraMgrRest() {
        stackVtable = lbl_8037F5E8;
        stackVtable = lbl_80345390;
    }
};

// Constructs or destroys an array member of CWorld with one element for each player. The array has to be reached from the
// world for the code to come out right.
template <class T, int Offset> struct PlayerArray {
    char unk_00[Offset];
    T items[CWorld::kMaxPlayers];
    PlayerArray() {}
    ~PlayerArray() {}
};
#define MEMBER_OFFSET(member) ((int)&((CWorld*)0)->member)
#define CONSTRUCT(T, member) new ((void*)self) PlayerArray<T, MEMBER_OFFSET(member)>
#define DESTROY(T, member) ((PlayerArray<T, MEMBER_OFFSET(member)>*)(void*)self)->~PlayerArray()

struct PointRow { Vec3f points[20]; };

extern "C" {
// Constructor. The menus come from the virtual heap.
CWorld* CWorld__ctor(CWorld* self, CGameMgr* game, GameSetup* setup) {
    OFF(void*, self, 0) = lbl_80373740;
    EventListener__Construct((char*)self + 4);
    OFF(void*, self, 0x1C) = lbl_8036E668;
    OFF(void*, self, 0) = lbl_8036E688;
    WeaponRegistry__ctor(&self->weapons);
    CONSTRUCT(Vec3f, startPos);
    CONSTRUCT(PointRow, unk_0074);
    self->game = game;
    self->setup = setup;
    SurfaceMap__Construct(&self->surfaceMap);
    new (&self->collision) CCollisionMgr;
    SurfaceType__Construct((char*)&self->surfaces);
    SurfacePairMap__Construct((char*)&self->surfaceMaterials);
    new (self->unk_1674) List<LevelObject>;
    CONSTRUCT(Lighting, lighting);
    LensFlare__Construct(&self->lensFlare);
    LevelAlo__Construct(&self->lightGlows);
    LevelObjectList__Construct(&self->levelObjects);
    new (&self->banner) ScrollingBanner;
    CONSTRUCT(CCameraMgr, cameraMgrs);
    CONSTRUCT(TakFreeCamera, freeCameras);
    CONSTRUCT(TakTetherCamera, tetherCameras);
    CONSTRUCT(OrbitCamera, orbitCameras);
    CONSTRUCT(TakBanjoCamera, banjoCameras);
    CONSTRUCT(TakFirstPersonCamera, firstPersonCameras);
    CONSTRUCT(FixedCamera, fixedCameras);
    CONSTRUCT(GeneralCamera, generalCameras);
    CONSTRUCT(LinkCamera, linkCameras);
    CONSTRUCT(AttachedCamera, attachedCameras);
    CONSTRUCT(SpectatorCamera, spectatorCameras);
    CONSTRUCT(FollowCamera, followCameras);
    CONSTRUCT(PathCamera, pathCameras);
    CONSTRUCT(SidePathCamera, sidePathCameras);
    CONSTRUCT(UserCamera, userCameras);
    CONSTRUCT(BoardCamera, boardCameras);
    CONSTRUCT(FlexibleCamera, flexibleCameras);
    CONSTRUCT(StickCamera, stickCameras);
    new (&self->actorLod) CameraLOD;

    int heap = MemPool__SetCurrent(gVirtualPool[0]);
    self->hud = new PauseMenu;
    self->mainMenu = 0;
    if (gRequestedLevel[0] == LEVEL_INTRO || gRequestedLevel[0] == LEVEL_TAK2_END) self->mainMenu = new MainMenu;
    self->loadMenu = new LoadGameMenu;
    self->saveMenu = new SaveGameMenu;
    MemPool__SetCurrent(heap);
    self->paused = 0;
    self->playerControl = 1;
    self->controlWasOff = 0;
    self->hud->messageOpen = 0;
    self->hud->ignoreSelect = 0;
    gWorld = self;
    self->unk_38B8 = 2;
    self->unk_38CC = 0.7f;
    self->numPlayers = 0;
    self->numPlayerModels = 0;
    self->unk_3898 = 0;
    self->unk_38B4 = 0;
    self->logEvents = 0;
    self->showHeap = 0;
    self->unk_38C8 = 0;
    self->numViews = 0;
    self->pausePending = 0;
    self->pauseOn = 0;
    self->pauseShowsMenu = 0;
    self->pauseStopsSound = 0;
    unsigned i;
    for (i = 0; i < self->setup->numPlayers; i++) {
        self->unk_389C[i] = 0.5f;
        for (int j = 0; j < 20; j++) {
            self->unk_0074[i][j].Set(0.0f, 0.0f, 0.0f);
            self->unk_0254[i][j] = 0.0f;
            self->unk_02F4[i][j] = 0;
        }
    }
    self->done = 0;
    self->quit = 0;
    self->backToIntro = 0;
    self->leaving = 0;
    self->inGame = 0;
    self->inputDisabled = 0;
    self->volumeFadeOn = 0;
    self->musicFadeRate = 0.0f;
    self->sfxFadeRate = 0.0f;
    self->sfxFadeTarget = 0.0f;
    self->musicFadeTarget = 0.0f;
    self->musicVolume = self->setup->musicVolume;
    self->sfxVolume = self->setup->sfxVolume;
    self->debugBoxTest = 0;
    self->currentGameSpeed = 1.0f;
    self->currentSmoothing = 0.95f;
    self->debugRayTest = 0;
    self->gameSpeed = 1.0f;
    self->smoothing = 0.95f;
    for (i = 0; i <= 1; i++) {
        self->players[i] = 0;
        self->unk_03E8[i] = 3;
    }
    for (i = 0; i <= 1; i++) {
        self->playerModels[i] = 0;
        self->startPos[i].Set((float)(i * 3), 0.0f, (float)(i * 3));
        self->startRot[i] = 0.0f;
    }
    gWorldObj410 = &self->surfaceMap;
    gCollision = &self->collision;
    gCollisionInner = &self->collision.pool;
    gSurfaces = &self->surfaces;
    gSurfaceMaterials = &self->surfaceMaterials;
    gCameraMgr = self->cameraMgrs;
    gWorldObj3818 = &self->actorLod;
    self->showProfiler = 0;
    self->napalm = 0;
    self->script = 0;
    self->environment = 0;
    self->splashes = 0;
    gWorldAlias = self;
    self->unk_3874 = 0;
    self->duckFlags = 0;
    Distort__InitializeSystem();
    return self;
}

// Destructor. The code comes out right only with a const parameter.
void CWorld__dtor(CWorld* self, const int flags) {
    OFF(void*, self, 0x1C) = lbl_8036E668;
    OFF(void*, self, 0) = lbl_8036E688;
    fn_80070E48(self);
    self->hud->levelEnded = 0;
    Task__KillMatching(0, 0);
    Distort__ShutdownSystem();
    ScreenRipples__Stop();
    EventNameRegistry__Clear((char*)&lbl_803D5328);
    LeafSystem__Clear(gWorldFx612);
    if (gWorldFx612) LeafSystem__Destroy((char*)gWorldFx612, 3);
    gWorldFx612 = 0;
    LevelObjectList__Remove(&self->levelObjects, &self->lightGlows);
    LevelObjectList__Remove(&self->levelObjects, &self->lensFlare);
    PathManager__DestroyInstance();
    SurfSurf__FreeNames(&lbl_803D3C58);
    CollPartRecord__FreeNames(lbl_803E0300);
    CutscenePlayer__Unload((char*)gGame->cutscenePlayer, 0);
    if (gWater) Water__dtor(gWater, 3);
    gWater = 0;
    if (gSplashes) CSplashMgr__dtor((char*)gSplashes, 3);
    gSplashes = 0;
    if (gTracks) {
        TireTrackMgr__FreeAllPieces(gTracks);
        if (gTracks) TireTrackMgr__Destroy(gTracks, 3);
    }
    gTracks = 0;
    if (self->script) delete self->script;
    CmdCon__RemoveAllContexts(gConsole);
    Cast__Clear((char*)gActorMgr);
    if (gActorMgr) Cast__Destroy((char*)gActorMgr, 3);
    gActorMgr = 0;
    if (self->environment) {
        if (self->environment) Environment__DestroyEntityList(self->environment, 3);
        self->environment = 0;
    }
    if (self->splashes) {
        if (self->splashes) SplashSpawner__dtor(self->splashes, 3);
        self->splashes = 0;
    }
    self->unk_3900 = 0;
    if (self->napalm) {
        delete self->napalm;
        self->napalm = 0;
    }
    if (gTuning) TuningTableList__Destroy(gTuning, 3);
    gTuning = 0;
    Render__DestroyAllObjects(gShadows);
    if (gShadows) Render__Destroy(gShadows, 3);
    gShadows = 0;
    GroundDecalMgr__Clear(gWorldFx40);
    if (gWorldFx40) GroundDecalMgr__Destroy(gWorldFx40, 3);
    gWorldFx40 = 0;
    gCameraMgr = 0;
    gWorldObj3818 = 0;
    Audio__PopAllLevelScopes(gSound);
    MeshLOD__Clear((char*)&lbl_803D61C4);
    CWorld__ShutdownSound(self);
    gWorldObj410 = 0;
    CCollisionMgr__Unload(gCollision);
    SurfaceType__Clear(gSurfaces);
    gSurfaceMaterials->Clear();
    gCollision = 0;
    gCollisionInner = 0;
    gSurfaces = 0;
    gSurfaceMaterials = 0;
    for (unsigned i = 0; i < self->numPlayerModels; i++) {
        if (self->playerModels[i]) {
            LoadContext__UnloadObject((char*)&gDataPath, self->playerModels[i]);
            ::operator delete(self->playerModels[i]);
            self->playerModels[i] = 0;
        }
    }
    LoadContext__Clear(&gDataPath);
    DefaultFont__Release();
    File__DestroyAll(0);
    if (self->hud) delete self->hud;
    if (self->mainMenu) delete self->mainMenu;
    if (self->loadMenu) delete self->loadMenu;
    if (self->saveMenu) delete self->saveMenu;
    fn_802752B8(1);
    lbl_80405684 = 1;
    gWorld = 0;
    LightMgr__Clear((char*)&lbl_803D617C);
    SaveGame__EnableSaveLevel((char*)gGame->saveGame);

    DESTROY(StickCamera, stickCameras);
    DESTROY(FlexibleCamera, flexibleCameras);
    DESTROY(BoardCamera, boardCameras);
    DESTROY(UserCamera, userCameras);
    DESTROY(SidePathCamera, sidePathCameras);
    DESTROY(PathCamera, pathCameras);
    DESTROY(FollowCamera, followCameras);
    DESTROY(SpectatorCamera, spectatorCameras);
    DESTROY(AttachedCamera, attachedCameras);
    DESTROY(LinkCamera, linkCameras);
    DESTROY(GeneralCamera, generalCameras);
    DESTROY(FixedCamera, fixedCameras);
    DESTROY(TakFirstPersonCamera, firstPersonCameras);
    DESTROY(TakBanjoCamera, banjoCameras);
    DESTROY(OrbitCamera, orbitCameras);
    DESTROY(TakTetherCamera, tetherCameras);
    DESTROY(TakFreeCamera, freeCameras);
    DESTROY(CameraMgrRest, cameraMgrs);
    ScrollingBanner__dtor(&self->banner, 2);
    LevelObjectList__Destroy(&self->levelObjects, 2);
    LightGlowSet__Destroy(&self->lightGlows, 2);
    LensFlare__Destroy(&self->lensFlare, 2);
    DESTROY(Lighting, lighting);
    ((List<LevelObject>*)self->unk_1674)->~List();
    SurfacePairMap__Destroy((char*)&self->surfaceMaterials, 2);
    SurfaceType__Destroy((char*)&self->surfaces, 2);
    CCollisionMgr__dtor(&self->collision, 2);
    OFF(void*, &self->surfaceMap, 0) = lbl_80381108;
    OFF(void*, &self->surfaceMap, 0) = lbl_80373600;
    WeaponRegistry__dtor(&self->weapons, 2);
    EventListener__Destroy((char*)self + 4, 0);
    OFF(void*, self, 0) = lbl_80373740;
    if (flags & 1) ::operator delete(self);
}

// Gives each of the two views its part of the screen, or all of it to the first one.
void CWorld__SetSplitScreen(CWorld* self, int split) {
    if (split) {
        if (gLevels[self->setup->level].flags & LEVEL_SPLIT_SIDE_BY_SIDE) {
            View__SetViewportRect(&((Scene*)SceneMgr__GetScene(self->views[0]))->view, 0.0f, 0.0f, 0.5f, 1.0f);
            View__SetViewportRect(&((Scene*)SceneMgr__GetScene(self->views[1]))->view, 0.5f, 0.0f, 0.5f, 1.0f);
        } else {
            View__SetViewportRect(&((Scene*)SceneMgr__GetScene(self->views[0]))->view, 0.0f, 0.0f, 1.0f, 0.5f);
            View__SetViewportRect(&((Scene*)SceneMgr__GetScene(self->views[1]))->view, 0.0f, 0.5f, 1.0f, 0.5f);
        }
        self->numViews = 2;
        self->setup->numViews = 2;
        SceneMgr__SetSceneEnabled(self->views[1], 1);
    } else {
        View__SetViewportRect(&((Scene*)SceneMgr__GetScene(self->views[0]))->view, 0.0f, 0.0f, 1.0f, 1.0f);
        self->numViews = 1;
        self->setup->numViews = 1;
        SceneMgr__SetSceneEnabled(self->views[1], 0);
    }
}

// CWorld::Init. Loads the requested level; 0 if a part that it needs cannot be loaded.
int CWorld__Load(CWorld* self) {
    if (lbl_80404EE8 && lbl_80404EE4) self->setup->state = SETUP_LEVEL;
    if (!self->setup->state) self->setup->state = SETUP_TITLE;
    self->setup->level = gRequestedLevel[0];
    self->setup->characters[0] = gGame->characters[0];
    if (gGame->IsTwoPlayerLevel(gWorld->setup->level)) {
        self->setup->characters[1] = gGame->characters[1];
        self->setup->numPlayers = 2;
    } else {
        self->setup->numPlayers = 1;
    }
    lbl_804058C8 = 0;
    Profiler__SetName(PROFILE_GAME_LOGIC, "Game logic", 0);
    Profiler__SetName(PROFILE_ENGINE_ADVANCE, "Engine advance", 0);
    Profiler__SetName(PROFILE_RENDER_MANAGER, "Render manager", 0);
    Profiler__SetName(PROFILE_ENV_ACTOR_INIT, "Env. actor init", 0);
    Profiler__SetName(PROFILE_WATER_INIT, "Water init", 0);
    fn_802752B8(1);
    lbl_80405684 = 1;
    MainHeap__ResetLowWaterMark();
    ts_Init(&gScriptSystem);
    CWorld__CreateRenderTargets(self);
    if (!ParticleMgr__LoadLibrary("particles\\Tak2Particles.dbl")) return 0;
    DefaultFont__Load("fonts\\karavan");
    if (gLevels[self->setup->level].flags & LEVEL_DINKY_GAME) CPersistentData__SetInt(&gGame->persistentData, "takanimal", 0);
    LoadingScreen__Begin((char*)&gGame->loadingScreen, gLevels[self->setup->level].loadTime);
    CWorld__InitSound(self);
    Timer__GetMilliseconds();
    LoadIdleCallback();
    CWorld__ResetVoiceOverCounts(self, kVoiceOverScopeLevel);
    LoadIdleCallback();
    LoadingScreen__LoadLevelArchive(&gGame->loadingScreen, CWorld__GetLevelDir(self));
    VariableContext__LoadWorldDbv(CWorld__GetLevelDir(self));
    SetMenuScreenSize(640.0f, 480.0f);
    switch (gLevels[self->setup->level].water) {
    case 0:
        break;
    case 2:
        if (!ParticleMgr__LoadLibrary("particles\\Tak2DirtyWaterParticles.dbl")) return 0;
        break;
    case 1:
        if (!ParticleMgr__LoadLibrary("particles\\Tak2WaterParticles.dbl")) return 0;
        break;
    }
    LoadIdleCallback();
    self->hud->Setup();
    LoadIdleCallback();
    gActorMgr = new CActorMgr;
    Profiler__InitStageTimingBars((char*)gActorMgr);
    LoadIdleCallback();
    self->environment = (Environment*)Environment__ctor((char*)::operator new(8));
    self->splashes = (SplashSpawner*)SplashSpawner__ctor(::operator new(1));
    gTuning = (TuningTableList*)TuningTableList__Construct((char*)::operator new(sizeof(TuningTableList)));
    LoadContext__Clear(&gDataPath);
    LoadContext__SetBasePath(&gDataPath, "");
    ItemDisplay__LoadIcons();
    self->lastResult = 2;
    self->numSameResults = 0;
    for (int i = 0; i < 2; i++) self->numResults[i] = 0;
    LoadIdleCallback();
    DisplayShake__Reset(lbl_803E0370);
    Gfx__SetClearColorEnabled(gLevels[self->setup->level].unk_14);
    ControllerMap__ResetAll();
    CEventDispatcher__Init((char*)&gEvents, 0xFFFF0000, (int)CAvatar__AsEventHandler);
    CEventDispatcher__Register((char*)&gEvents, (char*)self + 4, EVENT_TO_GAME);
    EventNameRegistry__Initialize(&lbl_803D5328, -0x101, -2, -1);
    for (int i = 0; lbl_8039AA98[i].name; i++) EventAddName(&lbl_803D5328, lbl_8039AA98[i].name, lbl_8039AA98[i].id);
    LoadIdleCallback();
    lbl_8040576C = EVENT_ACTOR_REMOVED;
    lbl_804056EC = 0xFFFF0054;
    lbl_804056F8 = EVENT_TO_ACTORS | 0x27;
    lbl_804056FC = EVENT_TO_ACTORS | 0x61;
    lbl_804056F0 = EVENT_TO_ACTORS | 0xF;
    lbl_804056F4 = EVENT_TO_AVATARS | EVENT_TO_ACTORS | 0x37;
    lbl_80405700 = EVENT_TO_ACTORS | 0xBE;
    lbl_80405704 = EVENT_TO_ACTORS | 0xBF;
    lbl_80405708 = EVENT_TO_ACTORS;
    lbl_8040570C = 0xFFFF;
    lbl_804056E8 = EVENT_TO_ACTORS | 0x2D;
    if (!CWorld__InitControllers(self)) return 0;
    LoadIdleCallback();
    if (!CWorld__LoadLevelData(self, self->setup->level)) return 0;
    LoadIdleCallback();
    if (!CWorld__InitViews(self)) return 0;
    LoadIdleCallback();
    if (!CWorld__InitPhysics(self)) return 0;
    LoadIdleCallback();
    if (!CWorld__LoadEffects(self)) return 0;
    LoadIdleCallback();
    if (!CWorld__LoadWeapons((char*)self)) return 0;
    LoadIdleCallback();
    CWorld__InitSoundOcclusion(self);
    LoadIdleCallback();
    TableSet__Load(gSurfaceMaterials, "tables\\SurfSurf.tbd");
    self->surfaceHot = (char*)CSurfaceTable__FindType(gSurfaces, "Hot", -1);
    self->surfaceLava = (char*)CSurfaceTable__FindType(gSurfaces, "Lava", -1);
    self->surfaceSlow = (char*)CSurfaceTable__FindType(gSurfaces, "Slow", -1);
    self->surfaceIceSlide = (char*)CSurfaceTable__FindType(gSurfaces, "IceSlide", -1);
    self->surfaceMud = (char*)CSurfaceTable__FindType(gSurfaces, "Mud", -1);
    LoadIdleCallback();
    SurfSurf__CopyNames(&lbl_803D3C58);
    CollPartRecord__CopyNames(lbl_803E0300);
    Profiler__Start(PROFILE_WATER_INIT);
    char levelPath[0x100];
    CWorld__GetLevelPath2(self, levelPath);
    Water__LoadLevelSurfaces(gWater, levelPath);
    LoadIdleCallback();
    Water__LoadPools(gSplashes, levelPath);
    LoadIdleCallback();
    Profiler__Stop(PROFILE_WATER_INIT);
    if (self->mainMenu && self->setup->level == LEVEL_INTRO) {
        self->mainMenu->LoadResource("shell\\frontend.dbl");
        self->loadMenu->LoadTextures("shell\\gadgets.dbl");
        self->saveMenu->LoadTextures("shell\\gadgets.dbl");
    }
    CWorld__LoadStartPositions(self);
    CWorld__PreloadLevel(self);
    gGame->moviePlaying = 0;
    gGame->idleTime = 0.0f;
    LoadIdleCallback();
    unsigned i;
    for (i = 0; i < self->setup->numPlayers; i++) {
        int dinkyGame = (gLevels[self->setup->level].flags >> 7) & 1;
        if (!dinkyGame && self->setup->characters[i]) self->setup->characters[i] = 0;
        CWorld__CreatePlayer(self, self->setup->characters[i], 1);
    }
    for (i = self->setup->numPlayers; i < self->setup->numPlayers + self->setup->numExtraActors; i++) {
        CWorld__CreatePlayer(self, self->setup->characters[i], 0);
    }
    LoadIdleCallback();
    int ok = 1;
    Profiler__Start(PROFILE_ENV_ACTOR_INIT);
    self->unk_3900 = 0;
    Environment__Load(self->environment, CWorld__GetLevelDir(self));
    Profiler__Stop(PROFILE_ENV_ACTOR_INIT);
    PartitionMgr__LoadInitialPartitions((char*)&gDataPath, self->setup->numPlayers + self->setup->numExtraActors, (float*)self->startPos,
                (char*)self->startRot);
    LoadIdleCallback();
    char scriptPath[0x100];
    CWorld__GetLevelPath(self, scriptPath);
    strcat(scriptPath, CWorld__GetLevelDir(self));
    LevelScript* script = new LevelScript(scriptPath);
    self->script = script;
    if (!script->script.threads[3]) ok = 0;
    if (!ok) {
        delete script;
        self->script = 0;
    }
    LoadIdleCallback();
    if (self->setup->level == LEVEL_HOLOJIM || self->setup->level == LEVEL_HOLOCHRIS) self->napalm = new NapalmManager;
    for (unsigned i = 0; i < self->numPlayers; i++) {
        CAvatar* player = self->players[i];
        if (player) Water__AddInteractingActor((char*)gWater, (int)player, 15.0f, 0.6f);
    }
    LoadIdleCallback();
    if (!CWorld__InitCameras(self)) return 0;
    LoadIdleCallback();
    LoadIdleCallback();
    Audio__SetMasterSfxVolume(gSound, self->setup->sfxVolume);
    Audio__SetMasterMusicVolume(gSound, self->setup->musicVolume);
    Audio__SetMasterDialogVolume(gSound, self->setup->sfxVolume);
    CWorld__StartMusic(self, 1);
    gTime.Reset(17);
    LoadIdleCallback();
    Clock__SetSingleStepLength(2);
    self->unk_1BBC = 0.0f;
    LoadIdleCallback();
    self->frame = 0;
    AvatarInventory__ClearRiftPieces((char*)self->players[0]->inventory);
    LoadIdleCallback();
    SaveGame__SaveCheckpoint((char*)gGame->saveGame, (int)self->environment);
    LoadIdleCallback();
    OFF(S32, self->environment, 4) = 0;
    VariableContext__CloseWorldDbv(CWorld__GetLevelDir(self));
    fn_802752B8(0);
    lbl_80405684 = 0;
    LoadIdleCallback();
    Environment__ClearEntityList(self->environment);
    CWorld__RespawnPlayers(self);
    if (gRequestedLevel[0] == LEVEL_INTRO) CWorld__SetPlayerControl(self, 0);
    LoadingScreen__End(&gGame->loadingScreen);
    FrameHook__Set(1, (int)CWorld__SelectViewLighting, (char*)self);
    FrameHook__Set(4, (int)fn_8006CBD8, (char*)self);
    for (int i = 0; i < self->numViews; i++) {
        if (((Scene*)SceneMgr__GetScene(self->views[i]))->type == kSceneTexture) SceneMgr__SetSceneEnabled(self->views[i], 0);
        else SceneMgr__SetSceneEnabled(self->views[i], 1);
        SceneMgr__InitSceneBuckets(self->views[i]);
    }
    WorldLighting__Apply((char*)self->lighting, 1);
    CWorld__ApplyPendingSave(self);
    TextureAnim__SetAllEnabled(1);
    lbl_804058C8 = 1;
    Fade__KillAll();
    Fade__StartOutPreset(2, 0, 0);
    self->fadeInFrame = self->frame + 3;
    PersistentData__SetValue(&gGame->persistentData, "visited", "", self->setup->level, 1);
    CPersistentData__SetInt(&gGame->persistentData, "savegameDisabled", 0);
    if (self->setup->state == SETUP_LEVEL) {
        // Shows the title of the level for two seconds, then fades it out in three.
        CTextItem__Reset(&self->hud->unk_6CF38);
        CTextItem__SetText(&self->hud->unk_6CF38, gLevels[self->setup->level].title);
        TextItem* title = &self->hud->unk_6CF38;
        float x = GetScreenWidthF() * 0.5f;
        CMenuItem__SetPos(title, x, GetScreenHeightF() * 0.85f);
        CTextItem__SetTextStyle(&self->hud->unk_6CF38, 40.0f, -2.0f, 0.5f, 0.0f, 0.0f);
        CMenuItem__SetPivot(&self->hud->unk_6CF38, 0.5f, 0.5f);
        CMenuItem__EnableShadow(&self->hud->unk_6CF38);
        Sphere__EnsureAnimSet(&self->hud->unk_6CF38, 0);
        UiAnimator__SetSmooth(&self->hud->unk_6CF38.anims->treeColor.a, 1);
        UiAnimator__SetKey(&self->hud->unk_6CF38.anims->treeColor.a, 0.0f, 1.0f);
        UiAnimator__SetKey(&self->hud->unk_6CF38.anims->treeColor.a, 2.0f, 1.0f);
        UiAnimator__SetKey(&self->hud->unk_6CF38.anims->treeColor.a, 5.0f, 0.0f);
        UiAnimator__Restart(&self->hud->unk_6CF38.anims->treeColor.a, 0);
    }
    for (i = 0; i < 2; i++) ((UpdateSwitches*)(void*)self)->on[i] = 1;
    lbl_803D617C.enabled = 1;
    LightMgr__Update(&lbl_803D617C);
    char* light = (char*)SceneLights__GetShadowLight();
    if (light) {
        for (unsigned i = 0; i < self->numPlayers; i++) {
            CAvatar* player = self->players[i];
            if (player) ShadowMgr__SetFollowsLight((unsigned)ShadowMgr__CreateShadow(player->ts, light, 1.0f), 1);
        }
    }
    Clock* clock = &gTime;
    if (clock->last > clock->maxDelta) clock->last -= clock->maxDelta;
    return 1;
}

// The running level.
void* CWorld__GetInstance() { return gWorldAlias; }

// The player nearest to a point, and the distance.
char* CWorld__FindNearestPlayer(CWorld* self, Vec3f* point, float* distance) {
    float nearest = 1e12f;
    CAvatar* best = 0;
    for (int i = 0; i < (int)self->setup->numPlayers; i++) {
        Vec3f toPlayer;
        toPlayer = self->players[i]->CActor::pos - *point;
        float length = toPlayer.Length();
        if (length < nearest) {
            best = self->players[i];
            nearest = length;
        }
    }
    *distance = nearest;
    return (char*)best;
}

// Reads the start positions and headings of the players from the variable file "player" of the level.
void CWorld__LoadStartPositions(CWorld* self) {
    char path[0x80];
    char name[0x10];
    CWorld__GetLevelFilePath(self, path, "player");
    char* context = (char*)"player";
    CmdCon__RemoveContext(gConsole, context);
    CmdCon__SetContextScriptPath(gConsole, context, path);
    for (int i = 0; i <= 1; i++) {
        sprintf(name, "startPos%d", i);
        Vec3f* pos = &self->startPos[i];
        pos->Zero();
        RegisterVec3(gConsole, context, name, pos, 0, 0, -1, 0);
        sprintf(name, "startRot%d", i);
        self->startRot[i] = 0.0f;
        RegisterFloat(gConsole, context, name, &self->startRot[i], 2, 0, -1, 0);
    }
    CConsole__ExecVarFile(gConsole, context);
}

// Gives the players control of their avatars, or takes it away.
void CWorld__SetPlayerControl(CWorld* self, int enable) {
    self->playerControl = enable;
    for (unsigned i = 0; i < self->setup->numPlayers; i++) {
        if (self->players[i]) CAvatar__EnableControl(self->players[i], enable);
    }
}

// Does any player control an avatar?
int CWorld__IsAnyPlayerControlled(CWorld* self) {
    int any = 0;
    for (unsigned i = 0; i < self->setup->numPlayers; i++) {
        if (self->players[i] && CAvatar__IsControlEnabled((char*)self->players[i])) any = 1;
    }
    return any;
}

// Sets up the main menu again, if there is one.
void CWorld__SetupMainMenu(CWorld* self) {
    if (self->mainMenu) self->mainMenu->Setup();
    self->setup->unk_1C = 0;
}

// Draws the menus. While the game is paused, the animators of the menu items below layer 0 stand still.
void CWorld__DrawMenus(CWorld* self) {
    if (gTime.mode == Clock::kPaused) UiAnimator__SetMinLayer(0);
    else UiAnimator__SetMinLayer(-1);
    self->loadMenu->Draw();
    self->saveMenu->Draw();
    if (self->mainMenu) self->mainMenu->RefreshTexture();
    self->hud->alchemy.CountMessageDown(gTime.delta * 0.001f);
    fn_8003CD2C();
}

// Updates the Dinky Temple, with the same choice of animators as CWorld__DrawMenus.
void CWorld__UpdateDinkyTemple() {
    if (gTime.mode == Clock::kPaused) UiAnimator__SetMinLayer(0);
    else UiAnimator__SetMinLayer(-1);
    gGame->dinkyTemple->Update();
}
}

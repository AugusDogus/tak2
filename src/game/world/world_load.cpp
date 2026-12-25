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
int RegisterVec3(CConsole* console, char* context, char* name, Vec3f* value, int, int, int, int) asm("fn_801C3164");
int RegisterFloat(CConsole* console, char* context, char* name, F32* value, int, int, int, int) asm("fn_801C29D8");

void fn_800669A0(CWorld* self);
void fn_80066AC8(CWorld* self, int enable);
}

// CWorld::updateActors and updateCameras as an array.
struct UpdateSwitches {
    char unk_000[0x394];
    S32 on[2];
};

inline void* operator new(unsigned, void* p) { return p; }

// WorldLighting with the constructor and the destructor that the header does not declare.
struct Lighting : WorldLighting {
    Lighting() asm("fn_802F7794");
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
CWorld* CWorld_ctor(CWorld* self, CGameMgr* game, GameSetup* setup) {
    OFF(void*, self, 0) = lbl_80373740;
    EventListener__Construct((char*)self + 4);
    OFF(void*, self, 0x1C) = lbl_8036E668;
    OFF(void*, self, 0) = lbl_8036E688;
    fn_800865B8(&self->weapons);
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
    fn_802F1F68(&self->lensFlare);
    LevelAlo__Construct(&self->lightGlows);
    fn_802F5748(&self->levelObjects);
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

    int heap = MemPool_SetCurrent(gVirtualPool[0]);
    self->hud = new PauseMenu;
    self->mainMenu = 0;
    if (gRequestedLevel[0] == LEVEL_INTRO || gRequestedLevel[0] == LEVEL_TAK2_END) self->mainMenu = new MainMenu;
    self->loadMenu = new LoadGameMenu;
    self->saveMenu = new SaveGameMenu;
    MemPool_SetCurrent(heap);
    self->paused = 0;
    self->playerControl = 1;
    self->controlWasOff = 0;
    self->hud->messageOpen = 0;
    self->hud->unk_6CF34 = 0;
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
void CWorld_dtor(CWorld* self, const int flags) {
    OFF(void*, self, 0x1C) = lbl_8036E668;
    OFF(void*, self, 0) = lbl_8036E688;
    fn_80070E48(self);
    self->hud->levelEnded = 0;
    Task__KillMatching(0, 0);
    fn_803091D4();
    fn_802F8504();
    EventNameRegistry__Clear((char*)&lbl_803D5328);
    LeafSystem__Clear(gWorldFx612);
    if (gWorldFx612) LeafSystem__Destroy((char*)gWorldFx612, 3);
    gWorldFx612 = 0;
    LevelObjectList__Remove(&self->levelObjects, &self->lightGlows);
    LevelObjectList__Remove(&self->levelObjects, &self->lensFlare);
    PathManager__DestroyInstance();
    fn_801B4EC4(&lbl_803D3C58);
    fn_802E7CD4(lbl_803E0300);
    fn_8003AC08((char*)gGame->cutscenePlayer, 0);
    if (gWater) fn_802DC678(gWater, 3);
    gWater = 0;
    if (gSplashes) fn_8018151C((char*)gSplashes, 3);
    gSplashes = 0;
    if (gTracks) {
        fn_802F7158(gTracks);
        if (gTracks) fn_802F6CB0(gTracks, 3);
    }
    gTracks = 0;
    if (self->script) delete self->script;
    fn_801C324C(gConsole);
    Cast__Clear((char*)gActorMgr);
    if (gActorMgr) Cast__Destroy((char*)gActorMgr, 3);
    gActorMgr = 0;
    if (self->environment) {
        if (self->environment) Environment__DestroyEntityList(self->environment, 3);
        self->environment = 0;
    }
    if (self->splashes) {
        if (self->splashes) fn_80088720(self->splashes, 3);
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
    fn_802EC018(gWorldFx40);
    if (gWorldFx40) GroundDecalMgr__Destroy(gWorldFx40, 3);
    gWorldFx40 = 0;
    gCameraMgr = 0;
    gWorldObj3818 = 0;
    Audio__PopAllLevelScopes((char*)gSound);
    fn_802809A0((char*)&lbl_803D61C4);
    fn_8006D4A8(self);
    gWorldObj410 = 0;
    fn_8021CA04(gCollision);
    SurfaceType__Clear(gSurfaces);
    gSurfaceMaterials->Clear();
    gCollision = 0;
    gCollisionInner = 0;
    gSurfaces = 0;
    gSurfaceMaterials = 0;
    for (unsigned i = 0; i < self->numPlayerModels; i++) {
        if (self->playerModels[i]) {
            fn_801CB5D4((char*)&gDataPath, self->playerModels[i]);
            ::operator delete(self->playerModels[i]);
            self->playerModels[i] = 0;
        }
    }
    fn_801CADA8(&gDataPath);
    fn_802C7904();
    File__DestroyAll(0);
    if (self->hud) delete self->hud;
    if (self->mainMenu) delete self->mainMenu;
    if (self->loadMenu) delete self->loadMenu;
    if (self->saveMenu) delete self->saveMenu;
    fn_802752B8(1);
    lbl_80405684 = 1;
    gWorld = 0;
    LightMgr__Clear((char*)&lbl_803D617C);
    fn_80070F8C((char*)gGame->saveGame);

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
    fn_80057F1C(&self->banner, 2);
    LevelObjectList__Destroy(&self->levelObjects, 2);
    fn_802EC438(&self->lightGlows, 2);
    LensFlare__Destroy(&self->lensFlare, 2);
    DESTROY(Lighting, lighting);
    ((List<LevelObject>*)self->unk_1674)->~List();
    fn_80256818((char*)&self->surfaceMaterials, 2);
    fn_80256DCC((char*)&self->surfaces, 2);
    fn_8021B96C(&self->collision, 2);
    OFF(void*, &self->surfaceMap, 0) = lbl_80381108;
    OFF(void*, &self->surfaceMap, 0) = lbl_80373600;
    fn_80086624(&self->weapons, 2);
    EventListener__Destroy((char*)self + 4, 0);
    OFF(void*, self, 0) = lbl_80373740;
    if (flags & 1) ::operator delete(self);
}

// Gives each of the two views its part of the screen, or all of it to the first one.
void fn_80065968(CWorld* self, int split) {
    if (split) {
        if (gLevels[self->setup->level].flags & LEVEL_SPLIT_SIDE_BY_SIDE) {
            View__SetViewportRect(&((Scene*)fn_8029ABE0(self->views[0]))->view, 0.0f, 0.0f, 0.5f, 1.0f);
            View__SetViewportRect(&((Scene*)fn_8029ABE0(self->views[1]))->view, 0.5f, 0.0f, 0.5f, 1.0f);
        } else {
            View__SetViewportRect(&((Scene*)fn_8029ABE0(self->views[0]))->view, 0.0f, 0.0f, 1.0f, 0.5f);
            View__SetViewportRect(&((Scene*)fn_8029ABE0(self->views[1]))->view, 0.0f, 0.5f, 1.0f, 0.5f);
        }
        self->numViews = 2;
        self->setup->numViews = 2;
        fn_8029C088(self->views[1], 1);
    } else {
        View__SetViewportRect(&((Scene*)fn_8029ABE0(self->views[0]))->view, 0.0f, 0.0f, 1.0f, 1.0f);
        self->numViews = 1;
        self->setup->numViews = 1;
        fn_8029C088(self->views[1], 0);
    }
}

// CWorld::Init. Loads the requested level; 0 if a part that it needs cannot be loaded.
int CWorld_Load(CWorld* self) {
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
    Profiler_SetName(PROFILE_GAME_LOGIC, "Game logic", 0);
    Profiler_SetName(PROFILE_ENGINE_ADVANCE, "Engine advance", 0);
    Profiler_SetName(PROFILE_RENDER_MANAGER, "Render manager", 0);
    Profiler_SetName(PROFILE_ENV_ACTOR_INIT, "Env. actor init", 0);
    Profiler_SetName(PROFILE_WATER_INIT, "Water init", 0);
    fn_802752B8(1);
    lbl_80405684 = 1;
    fn_801B8A0C();
    ts_Init(&gScriptSystem);
    fn_80070DB8(self);
    if (!fn_8028C864("particles\\Tak2Particles.dbl")) return 0;
    fn_802C78D8("fonts\\karavan");
    if (gLevels[self->setup->level].flags & LEVEL_DINKY_GAME) fn_80055000(&gGame->persistentData, "takanimal", 0);
    fn_80056064((char*)&gGame->loadingScreen, gLevels[self->setup->level].loadTime);
    fn_8006D1E4(self);
    fn_801BC6C4();
    LoadIdleCallback();
    fn_8006D858((char*)self, 0x200);
    LoadIdleCallback();
    fn_80055E38(&gGame->loadingScreen, CWorld_GetLevelDir(self));
    VariableContext__LoadWorldDbv(CWorld_GetLevelDir(self));
    fn_802D237C(640.0f, 480.0f);
    switch (gLevels[self->setup->level].water) {
    case 0:
        break;
    case 2:
        if (!fn_8028C864("particles\\Tak2DirtyWaterParticles.dbl")) return 0;
        break;
    case 1:
        if (!fn_8028C864("particles\\Tak2WaterParticles.dbl")) return 0;
        break;
    }
    LoadIdleCallback();
    self->hud->Setup();
    LoadIdleCallback();
    gActorMgr = new CActorMgr;
    Profiler__InitStageTimingBars((char*)gActorMgr);
    LoadIdleCallback();
    self->environment = (Environment*)fn_800879A0((char*)::operator new(8));
    self->splashes = (SplashSpawner*)fn_8008871C(::operator new(1));
    gTuning = (TuningTableList*)fn_801CD958((char*)::operator new(sizeof(TuningTableList)));
    fn_801CADA8(&gDataPath);
    LoadContext__SetBasePath(&gDataPath, "");
    fn_8004F318();
    self->lastResult = 2;
    self->numSameResults = 0;
    for (int i = 0; i < 2; i++) self->numResults[i] = 0;
    LoadIdleCallback();
    DisplayShake__Reset(lbl_803E0370);
    fn_802B3F94(gLevels[self->setup->level].unk_14);
    fn_80053FF4();
    CEventDispatcher_Init((char*)&gEvents, 0xFFFF0000, (int)fn_80070900);
    CEventDispatcher_Register((char*)&gEvents, (char*)self + 4, EVENT_TO_GAME);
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
    if (!fn_8006A5AC(self)) return 0;
    LoadIdleCallback();
    if (!fn_80067A48(self, self->setup->level)) return 0;
    LoadIdleCallback();
    if (!fn_80068928(self)) return 0;
    LoadIdleCallback();
    if (!fn_80069F40(self)) return 0;
    LoadIdleCallback();
    if (!CWorld_LoadEffects(self)) return 0;
    LoadIdleCallback();
    if (!fn_8006CAD8((char*)self)) return 0;
    LoadIdleCallback();
    fn_8006D308(self);
    LoadIdleCallback();
    fn_801CE824(gSurfaceMaterials, "tables\\SurfSurf.tbd");
    self->surfaceHot = (char*)CSurfaceTable_FindType(gSurfaces, "Hot", -1);
    self->surfaceLava = (char*)CSurfaceTable_FindType(gSurfaces, "Lava", -1);
    self->surfaceSlow = (char*)CSurfaceTable_FindType(gSurfaces, "Slow", -1);
    self->surfaceIceSlide = (char*)CSurfaceTable_FindType(gSurfaces, "IceSlide", -1);
    self->surfaceMud = (char*)CSurfaceTable_FindType(gSurfaces, "Mud", -1);
    LoadIdleCallback();
    fn_801B4D80(&lbl_803D3C58);
    fn_802E7B90(lbl_803E0300);
    Profiler_Start(PROFILE_WATER_INIT);
    char levelPath[0x100];
    fn_8006800C(self, levelPath);
    fn_802DD1E0(gWater, levelPath);
    LoadIdleCallback();
    fn_802FBDB4(gSplashes, levelPath);
    LoadIdleCallback();
    Profiler_Stop(PROFILE_WATER_INIT);
    if (self->mainMenu && self->setup->level == LEVEL_INTRO) {
        self->mainMenu->LoadResource("shell\\frontend.dbl");
        self->loadMenu->LoadTextures("shell\\gadgets.dbl");
        self->saveMenu->LoadTextures("shell\\gadgets.dbl");
    }
    fn_800669A0(self);
    fn_8006E660(self);
    gGame->moviePlaying = 0;
    gGame->idleTime = 0.0f;
    LoadIdleCallback();
    unsigned i;
    for (i = 0; i < self->setup->numPlayers; i++) {
        int dinkyGame = (gLevels[self->setup->level].flags >> 7) & 1;
        if (!dinkyGame && self->setup->characters[i]) self->setup->characters[i] = 0;
        fn_8006A754(self, self->setup->characters[i], 1);
    }
    for (i = self->setup->numPlayers; i < self->setup->numPlayers + self->setup->numExtraActors; i++) {
        fn_8006A754(self, self->setup->characters[i], 0);
    }
    LoadIdleCallback();
    int ok = 1;
    Profiler_Start(PROFILE_ENV_ACTOR_INIT);
    self->unk_3900 = 0;
    fn_80087A0C(self->environment, CWorld_GetLevelDir(self));
    Profiler_Stop(PROFILE_ENV_ACTOR_INIT);
    fn_801CD1E0((char*)&gDataPath, self->setup->numPlayers + self->setup->numExtraActors, (float*)self->startPos,
                (char*)self->startRot);
    LoadIdleCallback();
    char scriptPath[0x100];
    fn_80067FA8(self, scriptPath);
    strcat(scriptPath, CWorld_GetLevelDir(self));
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
    if (!fn_80068B68(self)) return 0;
    LoadIdleCallback();
    LoadIdleCallback();
    Audio__SetMasterSfxVolume(gSound, self->setup->sfxVolume);
    Audio__SetMasterMusicVolume(gSound, self->setup->musicVolume);
    Audio__SetMasterDialogVolume(gSound, self->setup->sfxVolume);
    fn_8006D520(self, 1);
    gTime.Reset(17);
    LoadIdleCallback();
    fn_802992A8(2);
    self->unk_1BBC = 0.0f;
    LoadIdleCallback();
    self->frame = 0;
    fn_8011C6CC((char*)self->players[0]->inventory);
    LoadIdleCallback();
    fn_8007177C((char*)gGame->saveGame, (int)self->environment);
    LoadIdleCallback();
    OFF(S32, self->environment, 4) = 0;
    fn_801C6760(CWorld_GetLevelDir(self));
    fn_802752B8(0);
    lbl_80405684 = 0;
    LoadIdleCallback();
    Environment__ClearEntityList(self->environment);
    fn_8006D18C(self);
    if (gRequestedLevel[0] == LEVEL_INTRO) fn_80066AC8(self, 0);
    fn_80056A40(&gGame->loadingScreen);
    fn_80299138(1, (int)fn_8006CAFC, (char*)self);
    fn_80299138(4, (int)fn_8006CBD8, (char*)self);
    for (int i = 0; i < self->numViews; i++) {
        if (((Scene*)fn_8029ABE0(self->views[i]))->type == kSceneTexture) fn_8029C088(self->views[i], 0);
        else fn_8029C088(self->views[i], 1);
        fn_8029A88C(self->views[i]);
    }
    fn_802F7BEC((char*)self->lighting, 1);
    fn_80070A18(self);
    TextureAnim__SetAllEnabled(1);
    lbl_804058C8 = 1;
    Fade__KillAll();
    fn_80299590(2, 0, 0);
    self->fadeInFrame = self->frame + 3;
    PersistentData__SetValue(&gGame->persistentData, "visited", "", self->setup->level, 1);
    fn_80055000(&gGame->persistentData, "savegameDisabled", 0);
    if (self->setup->state == SETUP_LEVEL) {
        // Shows the title of the level for two seconds, then fades it out in three.
        fn_802D6DF4(&self->hud->unk_6CF38);
        CTextItem_SetText(&self->hud->unk_6CF38, gLevels[self->setup->level].title);
        TextItem* title = &self->hud->unk_6CF38;
        float x = GetScreenWidthF() * 0.5f;
        CMenuItem_SetPos(title, x, GetScreenHeightF() * 0.85f);
        fn_802D89C8(&self->hud->unk_6CF38, 40.0f, -2.0f, 0.5f, 0.0f, 0.0f);
        CMenuItem_SetSize(&self->hud->unk_6CF38, 0.5f, 0.5f);
        fn_802D3EAC(&self->hud->unk_6CF38);
        Sphere__EnsureAnimSet(&self->hud->unk_6CF38, 0);
        fn_802C71CC(&self->hud->unk_6CF38.anims->treeColor, 1);
        fn_802C6DA8(&self->hud->unk_6CF38.anims->treeColor, 0.0f, 1.0f);
        fn_802C6DA8(&self->hud->unk_6CF38.anims->treeColor, 2.0f, 1.0f);
        fn_802C6DA8(&self->hud->unk_6CF38.anims->treeColor, 5.0f, 0.0f);
        UiAnimator__Restart(&self->hud->unk_6CF38.anims->treeColor, 0);
    }
    for (i = 0; i < 2; i++) ((UpdateSwitches*)(void*)self)->on[i] = 1;
    lbl_803D617C.enabled = 1;
    fn_80278B1C(&lbl_803D617C);
    char* light = (char*)fn_8028B3F8();
    if (light) {
        for (unsigned i = 0; i < self->numPlayers; i++) {
            CAvatar* player = self->players[i];
            if (player) fn_8029D5BC((unsigned)ShadowMgr__CreateShadow(player->ts, light, 1.0f), 1);
        }
    }
    Clock* clock = &gTime;
    if (clock->last > clock->maxDelta) clock->last -= clock->maxDelta;
    return 1;
}

// The running level.
void* fn_80066874() { return gWorldAlias; }

// The player nearest to a point, and the distance.
char* fn_8006687C(CWorld* self, Vec3f* point, float* distance) {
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
void fn_800669A0(CWorld* self) {
    char path[0x80];
    char name[0x10];
    fn_80068070(self, path, "player");
    char* context = (char*)"player";
    fn_801C1D78(gConsole, context);
    fn_801C211C(gConsole, context, path);
    for (int i = 0; i <= 1; i++) {
        sprintf(name, "startPos%d", i);
        Vec3f* pos = &self->startPos[i];
        pos->Zero();
        RegisterVec3(gConsole, context, name, pos, 0, 0, -1, 0);
        sprintf(name, "startRot%d", i);
        self->startRot[i] = 0.0f;
        RegisterFloat(gConsole, context, name, &self->startRot[i], 2, 0, -1, 0);
    }
    CConsole_ExecVarFile(gConsole, context);
}

// Gives the players control of their avatars, or takes it away.
void fn_80066AC8(CWorld* self, int enable) {
    self->playerControl = enable;
    for (unsigned i = 0; i < self->setup->numPlayers; i++) {
        if (self->players[i]) fn_8010F108(self->players[i], enable);
    }
}

// Does any player control an avatar?
int fn_80066B3C(CWorld* self) {
    int any = 0;
    for (unsigned i = 0; i < self->setup->numPlayers; i++) {
        if (self->players[i] && fn_8010F17C((char*)self->players[i])) any = 1;
    }
    return any;
}

// Sets up the main menu again, if there is one.
void fn_80066BB8(CWorld* self) {
    if (self->mainMenu) self->mainMenu->Setup();
    self->setup->unk_1C = 0;
}

// Draws the menus. While the game is paused, the animators of the menu items below layer 0 stand still.
void fn_80066C10(CWorld* self) {
    if (gTime.mode == Clock::kPaused) fn_802C69C4(0);
    else fn_802C69C4(-1);
    self->loadMenu->Draw();
    self->saveMenu->Draw();
    if (self->mainMenu) self->mainMenu->RefreshTexture();
    self->hud->alchemy.CountMessageDown(gTime.delta * 0.001f);
    fn_8003CD2C();
}

// Updates the Dinky Temple, with the same choice of animators as fn_80066C10.
void fn_80066D00() {
    if (gTime.mode == Clock::kPaused) fn_802C69C4(0);
    else fn_802C69C4(-1);
    gGame->dinkyTemple->Update();
}
}

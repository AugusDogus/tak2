// CWorld, a running level: construction, destruction and loading, the split of the screen, player control and the update of
// the menus.
#include "game/functions.h"
#include "game/actor_mgr.h"
#include "game/avatar.h"
#include "game/chain.h"
#include "game/effect.h"
#include "game/engine.h"
#include "game/impact.h"
#include "game/level.h"
#include "game/level_script.h"
#include "game/light.h"
#include "game/napalm.h"
#include "game/offset.h"
#include "game/simple.h"
#include "game/surface_pairs.h"
#include "game/surface_types.h"
#include "game/variables.h"
#include "game/water.h"
#include "game/world.h"
#include "game/inline/placement_new.h"

extern "C" {
const char* gAttractMovies[] = { "Attract1", "Attract2", "Attract3", "Attract4" };     // run when nobody touches the main menu
}

extern "C" {
CWorld* gWorld = 0;
CWorld* gWorldAlias = 0;                     // the same pointer
extern S32 gLevelLoading;                    // 1 while a level is loaded or removed, never read
extern S32 gTextureAnimsEnabled;                    // 0 while a level loads: new texture animations are off
// Ids of events that the actors send, 0 for none.

// Bind a value to a console variable. These calls do not set the limits, which are the last arguments.
int RegisterVec3(CConsole* console, char* context, char* name, Vec3f* value, int, int, int, int) asm("VarVector__Create");
int RegisterFloat(CConsole* console, char* context, char* name, F32* value, int, int, int, int) asm("VarRealUnit__CreateWithUnit");
}

inline SurfaceMap::~SurfaceMap() {}

// The menus come from the virtual heap.
CWorld::CWorld(CGameMgr* owner, GameSetup* settings) : game(owner), setup(settings) {
    MemHeap* heap = MemPool__SetCurrent(gHeapInfo.virtualHeap);
    hud = new PauseMenu;
    mainMenu = 0;
    if (gLevelRequest.level == LEVEL_INTRO || gLevelRequest.level == LEVEL_TAK2_END) mainMenu = new MainMenu;
    loadMenu = new LoadGameMenu;
    saveMenu = new SaveGameMenu;
    MemPool__SetCurrent(heap);
    paused = 0;
    playerControl = 1;
    controlWasOff = 0;
    hud->messageOpen = 0;
    hud->ignoreSelect = 0;
    gWorld = this;
    unk_38B8 = 2;
    unk_38CC = 0.7f;
    numPlayers = 0;
    numPlayerModels = 0;
    unk_3898 = 0;
    unk_38B4 = 0;
    logEvents = 0;
    showHeap = 0;
    unk_38C8 = 0;
    numViews = 0;
    pausePending = 0;
    pauseOn = 0;
    pauseShowsMenu = 0;
    pauseStopsSound = 0;
    unsigned i;
    for (i = 0; i < setup->numPlayers; i++) {
        unk_389C[i] = 0.5f;
        for (int j = 0; j < 20; j++) {
            unk_0074[i][j].Set(0.0f, 0.0f, 0.0f);
            unk_0254[i][j] = 0.0f;
            unk_02F4[i][j] = 0;
        }
    }
    done = 0;
    quit = 0;
    backToIntro = 0;
    leaving = 0;
    isNewAdventure = 0;
    inputDisabled = 0;
    volumeFadeOn = 0;
    musicFadeRate = 0.0f;
    sfxFadeRate = 0.0f;
    sfxFadeTarget = 0.0f;
    musicFadeTarget = 0.0f;
    musicVolume = setup->musicVolume;
    sfxVolume = setup->sfxVolume;
    debugBoxTest = 0;
    currentGameSpeed = 1.0f;
    currentSmoothing = 0.95f;
    debugRayTest = 0;
    gameSpeed = 1.0f;
    smoothing = 0.95f;
    for (i = 0; i <= 1; i++) {
        players[i] = 0;
        unk_03E8[i] = 3;
    }
    for (i = 0; i <= 1; i++) {
        playerModels[i] = 0;
        startPos[i].Set((float)(i * 3), 0.0f, (float)(i * 3));
        startRot[i] = 0.0f;
    }
    gSurfaceMap = &surfaceMap;
    gCollision = &collision;
    gCollisionPool = &collision.pool;
    gSurfaces = &surfaces;
    gSurfaceMaterials = &surfaceMaterials;
    gCameraMgr = cameraMgrs;
    gActorLod = &actorLod;
    showProfiler = 0;
    napalm = 0;
    script = 0;
    environment = 0;
    splashes = 0;
    gWorldAlias = this;
    unk_3874 = 0;
    duckFlags = 0;
    Distort__InitializeSystem();
}

CWorld::~CWorld() {
    CWorld__OnDestroy(this);
    hud->levelEnded = 0;
    Task__KillMatching(0, 0);
    Distort__ShutdownSystem();
    ScreenRipples__Stop();
    EventNameRegistry__Clear(&gEventNames);
    LeafSystem__Clear(gLeafSystem);
    if (gLeafSystem) LeafSystem__Destroy(gLeafSystem, 3);
    gLeafSystem = 0;
    LevelObjectList__Remove(&levelObjects, &lightGlows);
    LevelObjectList__Remove(&levelObjects, &lensFlare);
    PathManager__DestroyInstance();
    SurfSurf__FreeNames(&gSurfSurfRecord);
    CollPartRecord__FreeNames(&gCollPartRecord);
    CutscenePlayer__Unload(gGame->cutscenePlayer, 0);
    if (gWater) Water__dtor(gWater, 3);
    gWater = 0;
    delete gSplashes;
    gSplashes = 0;
    if (gTireTracks) {
        TireTrackMgr__FreeAllPieces(gTireTracks);
        delete gTireTracks;
    }
    gTireTracks = 0;
    delete script;
    CmdCon__RemoveAllContexts(gConsole);
    Cast__Clear(gActorMgr);
    if (gActorMgr) CActorMgr__dtor(gActorMgr, 3);
    gActorMgr = 0;
    if (environment) {
        delete environment;
        environment = 0;
    }
    if (splashes) {
        delete splashes;
        splashes = 0;
    }
    unk_3900 = 0;
    if (napalm) {
        delete napalm;
        napalm = 0;
    }
    delete gTuning;
    gTuning = 0;
    GroundShadowMgr__DestroyAll(gShadows);
    delete gShadows;
    gShadows = 0;
    GroundDecalMgr__Clear(gGroundDecals);
    if (gGroundDecals) GroundDecalMgr__Destroy(gGroundDecals, 3);
    gGroundDecals = 0;
    gCameraMgr = 0;
    gActorLod = 0;
    Audio__PopAllListeners(gSound);
    MeshLOD__Clear(&gMeshLod);
    CWorld__ShutdownSound(this);
    gSurfaceMap = 0;
    CCollisionMgr__Unload(gCollision);
    SurfaceType__Clear(gSurfaces);
    gSurfaceMaterials->Clear();
    gCollision = 0;
    gCollisionPool = 0;
    gSurfaces = 0;
    gSurfaceMaterials = 0;
    for (unsigned i = 0; i < numPlayerModels; i++) {
        if (playerModels[i]) {
            LoadContext__UnloadObject(&gDataPath, playerModels[i]);
            delete playerModels[i];
            playerModels[i] = 0;
        }
    }
    LoadContext__Clear(&gDataPath);
    DefaultFont__Release();
    File__DestroyAll(0);
    delete hud;
    delete mainMenu;
    delete loadMenu;
    delete saveMenu;
    fn_802752B8(1);
    gLevelLoading = 1;
    gWorld = 0;
    // The compiler drops these two. The original had something here that left no code: without it the variables of this function
    // get other places on the stack.
    gLevelLoading = 1;
    gWorld = 0;
    LightMgr__Clear(&gLightMgr);
    SaveGame__EnableSaveLevel(gGame->saveGame);
}

extern "C" {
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

}

// Loads the requested level; 0 if a part that it needs cannot be loaded.
int CWorld::Init() {
    if (gSkipTitle && gSkipTitleOnce) setup->state = SETUP_LEVEL;
    if (!setup->state) setup->state = SETUP_TITLE;
    setup->level = gLevelRequest.level;
    setup->characters[0] = gGame->characters[0];
    if (gGame->IsTwoPlayerLevel(gWorld->setup->level)) {
        setup->characters[1] = gGame->characters[1];
        setup->numPlayers = 2;
    } else {
        setup->numPlayers = 1;
    }
    gTextureAnimsEnabled = 0;
    Profiler__SetName(PROFILE_GAME_LOGIC, "Game logic", 0);
    Profiler__SetName(PROFILE_ENGINE_ADVANCE, "Engine advance", 0);
    Profiler__SetName(PROFILE_RENDER_MANAGER, "Render manager", 0);
    Profiler__SetName(PROFILE_ENV_ACTOR_INIT, "Env. actor init", 0);
    Profiler__SetName(PROFILE_WATER_INIT, "Water init", 0);
    fn_802752B8(1);
    gLevelLoading = 1;
    MainHeap__ResetLowWaterMark();
    ts_Init(&gScriptSystem);
    CWorld__CreateRenderTargets(this);
    if (!ParticleMgr__LoadLibrary("particles\\Tak2Particles.dbl")) return 0;
    DefaultFont__Load("fonts\\karavan");
    if (gLevels[setup->level].flags & LEVEL_DINKY_GAME) CPersistentData__SetInt(&gGame->persistentData, "takanimal", 0);
    LoadingScreen__Begin(&gGame->loadingScreen, gLevels[setup->level].loadTime);
    CWorld__InitSound(this);
    Timer__GetMilliseconds();
    LoadIdleCallback();
    CWorld__ResetVoiceOverCounts(this, kVoiceOverScopeLevel);
    LoadIdleCallback();
    LoadingScreen__LoadLevelArchive(&gGame->loadingScreen, CWorld__GetLevelDir(this));
    VariableContext__LoadWorldDbv(CWorld__GetLevelDir(this));
    SetMenuScreenSize(640.0f, 480.0f);
    switch (gLevels[setup->level].water) {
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
    hud->Setup();
    LoadIdleCallback();
    gActorMgr = new CActorMgr;
    Profiler__InitStageTimingBars(gActorMgr);
    LoadIdleCallback();
    environment = Environment__ctor((Environment*)::operator new(sizeof(Environment)));
    splashes = new SplashSpawner;
    gTuning = TuningTableList__Construct((TuningTableList*)((char*)::operator new(sizeof(TuningTableList))));
    LoadContext__Clear(&gDataPath);
    LoadContext__SetBasePath(&gDataPath, "\0");    // the second empty text, as in CGameMgr__LoadPermanentData
    ItemDisplay__LoadIcons();
    lastResult = 2;
    numSameResults = 0;
    for (int i = 0; i < 2; i++) numResults[i] = 0;
    LoadIdleCallback();
    MotionBlur__Reset(&gDisplayShake);
    Gfx__SetClearColorEnabled(gLevels[setup->level].unk_14);
    ControllerMap__ResetAll();
    CEventDispatcher__Init(&gEvents, 0xFFFF0000, (EventHandler* (*)(CActor*))CAvatar__AsEventHandler);
    CEventDispatcher__Register(&gEvents, (EventHandler*)((char*)this + 4), EVENT_TO_GAME);
    EventNameRegistry__Initialize(&gEventNames, -0x101, -2, -1);
    for (int i = 0; gDefaultEventNames[i].name; i++) EventAddName(&gEventNames, gDefaultEventNames[i].name, gDefaultEventNames[i].id);
    LoadIdleCallback();
    gEventActorRemoved = EVENT_ACTOR_REMOVED;
    gEventDestroyed = 0xFFFF0054;
    gEventTouched = EVENT_TO_ACTORS | 0x27;
    gEventTouchedBy = EVENT_TO_ACTORS | 0x61;
    gEventWeaponHit = EVENT_TO_ACTORS | 0xF;
    gEventHitLanded = EVENT_TO_AVATARS | EVENT_TO_ACTORS | 0x37;
    gEventProtagonistOn = EVENT_TO_ACTORS | 0xBE;
    gEventProtagonistOff = EVENT_TO_ACTORS | 0xBF;
    gIgnoredActorEvents = EVENT_TO_ACTORS;
    gEventNumberMask = 0xFFFF;
    gEventRanIntoWall = EVENT_TO_ACTORS | 0x2D;
    if (!CWorld__InitControllers(this)) return 0;
    LoadIdleCallback();
    if (!CWorld__LoadLevelData(this, setup->level)) return 0;
    LoadIdleCallback();
    if (!CWorld__InitViews(this)) return 0;
    LoadIdleCallback();
    if (!CWorld__InitPhysics(this)) return 0;
    LoadIdleCallback();
    if (!CWorld__LoadEffects(this)) return 0;
    LoadIdleCallback();
    if (!CWorld__LoadWeapons(this)) return 0;
    LoadIdleCallback();
    CWorld__InitSoundOcclusion(this);
    LoadIdleCallback();
    TableSet__Load(gSurfaceMaterials, "tables\\SurfSurf.tbd");
    surfaceHot = CSurfaceTable__FindType(gSurfaces, "Hot", -1);
    surfaceLava = CSurfaceTable__FindType(gSurfaces, "Lava", -1);
    surfaceSlow = CSurfaceTable__FindType(gSurfaces, "Slow", -1);
    surfaceIceSlide = CSurfaceTable__FindType(gSurfaces, "IceSlide", -1);
    surfaceMud = CSurfaceTable__FindType(gSurfaces, "Mud", -1);
    LoadIdleCallback();
    SurfSurf__CopyNames(&gSurfSurfRecord);
    CollPartRecord__CopyNames(&gCollPartRecord);
    Profiler__Start(PROFILE_WATER_INIT);
    char levelPath[0x100];
    CWorld__GetLevelPath2(this, levelPath);
    Water__LoadLevelSurfaces(gWater, levelPath);
    LoadIdleCallback();
    Water__LoadPools(gSplashes, levelPath);
    LoadIdleCallback();
    Profiler__Stop(PROFILE_WATER_INIT);
    if (mainMenu && setup->level == LEVEL_INTRO) {
        mainMenu->LoadTextures("shell\\frontend.dbl");
        loadMenu->LoadTextures("shell\\gadgets.dbl");
        saveMenu->LoadTextures("shell\\gadgets.dbl");
    }
    CWorld__LoadStartPositions(this);
    CWorld__PreloadLevel(this);
    gGame->moviePlaying = 0;
    gGame->idleTime = 0.0f;
    LoadIdleCallback();
    unsigned i;
    for (i = 0; i < setup->numPlayers; i++) {
        int dinkyGame = (gLevels[setup->level].flags >> 7) & 1;
        if (!dinkyGame && setup->characters[i]) setup->characters[i] = 0;
        CWorld__CreatePlayer(this, setup->characters[i], 1);
    }
    for (i = setup->numPlayers; i < setup->numPlayers + setup->numExtraActors; i++) {
        CWorld__CreatePlayer(this, setup->characters[i], 0);
    }
    LoadIdleCallback();
    int ok = 1;
    Profiler__Start(PROFILE_ENV_ACTOR_INIT);
    unk_3900 = 0;
    Environment__Load(environment, CWorld__GetLevelDir(this));
    Profiler__Stop(PROFILE_ENV_ACTOR_INIT);
    PartitionMgr__LoadInitialPartitions(&gDataPath, setup->numPlayers + setup->numExtraActors, startPos,
                                         startRot);
    LoadIdleCallback();
    char scriptPath[0x100];
    CWorld__GetLevelPath(this, scriptPath);
    strcat(scriptPath, CWorld__GetLevelDir(this));
    LevelScript* loaded = new LevelScript(scriptPath);
    script = loaded;
    if (!loaded->script.threads[3]) ok = 0;
    if (!ok) {
        delete loaded;
        script = 0;
    }
    LoadIdleCallback();
    if (setup->level == LEVEL_HOLOJIM || setup->level == LEVEL_HOLOCHRIS) napalm = new NapalmManager;
    for (unsigned i = 0; i < numPlayers; i++) {
        CAvatar* player = players[i];
        if (player) Water__AddInteractingActor(gWater, player, 15.0f, 0.6f);
    }
    LoadIdleCallback();
    if (!CWorld__InitCameras(this)) return 0;
    LoadIdleCallback();
    LoadIdleCallback();
    Audio__SetMasterSfxVolume(gSound, setup->sfxVolume);
    Audio__SetMasterMusicVolume(gSound, setup->musicVolume);
    Audio__SetMasterDialogVolume(gSound, setup->sfxVolume);
    CWorld__StartMusic(this, 1);
    gTime.Reset(17);
    LoadIdleCallback();
    Clock__SetSingleStepLength(2);
    unk_1BBC = 0.0f;
    LoadIdleCallback();
    frame = 0;
    AvatarInventory__ClearRiftPieces(players[0]->inventory);
    LoadIdleCallback();
    SaveGame__SaveCheckpoint(gGame->saveGame, environment);
    LoadIdleCallback();
    environment->loaded = 0;
    VariableContext__CloseWorldDbv(CWorld__GetLevelDir(this));
    fn_802752B8(0);
    gLevelLoading = 0;
    LoadIdleCallback();
    Environment__ClearEntityList(environment);
    CWorld__RespawnPlayers(this);
    if (gLevelRequest.level == LEVEL_INTRO) CWorld__SetPlayerControl(this, 0);
    LoadingScreen__End(&gGame->loadingScreen);
    FrameHook__Set(kFrameHook_BeforeScene, (void (*)(void*))CWorld__SelectViewLighting, this);
    FrameHook__Set(kFrameHook_AfterSprites, (void (*)(void*))CWorld__AfterSpritesHook, this);
    for (int i = 0; i < numViews; i++) {
        if (((Scene*)SceneMgr__GetScene(views[i]))->type == kSceneTexture) SceneMgr__SetSceneEnabled(views[i], 0);
        else SceneMgr__SetSceneEnabled(views[i], 1);
        SceneMgr__InitSceneBuckets(views[i]);
    }
    WorldLighting__Apply(lighting, 1);
    CWorld__ApplyPendingSave(this);
    TextureAnim__SetAllEnabled(1);
    gTextureAnimsEnabled = 1;
    Fade__KillAll();
    Fade__StartOutPreset(2, 0, 0);
    fadeInFrame = frame + 3;
    PersistentData__SetValue(&gGame->persistentData, "visited", "", setup->level, 1);
    CPersistentData__SetInt(&gGame->persistentData, "savegameDisabled", 0);
    if (setup->state == SETUP_LEVEL) {
        // Shows the title of the level for two seconds, then fades it out in three.
        CTextItem__Reset(&hud->unk_6CF38);
        CTextItem__SetText(&hud->unk_6CF38, gLevels[setup->level].title);
        TextItem* title = &hud->unk_6CF38;
        float x = GetScreenWidthF() * 0.5f;
        CMenuItem__SetPos(title, x, GetScreenHeightF() * 0.85f);
        CTextItem__SetTextStyle(&hud->unk_6CF38, 40.0f, -2.0f, 0.5f, 0.0f, 0.0f);
        CMenuItem__SetPivot(&hud->unk_6CF38, 0.5f, 0.5f);
        CMenuItem__EnableShadow(&hud->unk_6CF38);
        CMenuItem__EnsureAnimSet(&hud->unk_6CF38, 0);
        UiAnimator__SetSmooth(&hud->unk_6CF38.anims->treeColor.a, 1);
        UiAnimator__SetKey(&hud->unk_6CF38.anims->treeColor.a, 0.0f, 1.0f);
        UiAnimator__SetKey(&hud->unk_6CF38.anims->treeColor.a, 2.0f, 1.0f);
        UiAnimator__SetKey(&hud->unk_6CF38.anims->treeColor.a, 5.0f, 0.0f);
        UiAnimator__Restart(&hud->unk_6CF38.anims->treeColor.a, 0);
    }
    for (i = 0; i < 2; i++) updating[i] = 1;
    gLightMgr.enabled = 1;
    LightMgr__Update(&gLightMgr);
    HwLight* light = (HwLight*)SceneLights__GetShadowLight();
    if (light) {
        for (unsigned i = 0; i < numPlayers; i++) {
            CAvatar* player = players[i];
            if (player) ShadowMgr__SetFollowsLight(ShadowMgr__CreateShadow(player->ts, light, 1.0f), 1);
        }
    }
    Clock* clock = &gTime;
    if (clock->last > clock->maxDelta) clock->last -= clock->maxDelta;
    return 1;
}

extern "C" {
// The running level.
CWorld* CWorld__GetInstance() { return gWorldAlias; }

// The player nearest to a point, and the distance.
CAvatar* CWorld__FindNearestPlayer(CWorld* self, Vec3f* point, float* distance) {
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
    return best;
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
        if (self->players[i] && CAvatar__IsControlEnabled(self->players[i])) any = 1;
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
void CWorld__UpdateDinkyTemple(CWorld*) {
    if (gTime.mode == Clock::kPaused) UiAnimator__SetMinLayer(0);
    else UiAnimator__SetMinLayer(-1);
    gGame->dinkyTemple->Update();
}
}

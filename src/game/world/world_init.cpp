// Start of a level (CWorld): views, cameras, gravity, effects, controllers and players. The speed of the game is at the end.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/inline/camera.h"
#include "game/chain.h"
#include "game/collision.h"
#include "game/effect.h"
#include "game/engine.h"
#include "game/files.h"
#include "game/gfx.h"
#include "game/impact.h"
#include "game/level.h"
#include "game/light.h"
#include "game/model.h"
#include "game/path.h"
#include "game/surface_pairs.h"
#include "game/variables.h"
#include "game/water.h"
#include "game/world.h"

// Row of chunk 0x90 of the level database: a particle emitter that belongs to the level.
struct LevelEmitter {
    Vec3f pos;
    char unk_0C[0xC];
    U16 disabled;                       // 0x18
    char unk_1A[2];
    F32 nearDist;                       // 0x1C
    F32 farDist;                        // 0x20
    char effect[1];                     // 0x24, then the name of a path for its particles, which may be empty
};
OFFSET_CHECK(LevelEmitter, effect, 0x24);

enum { kChunkEmitters = 0x90, kChunk91 = 0x91 };

extern "C" {
#ifdef WHOLE_UNIT
AvatarInventory gAvatarInventories[2];        // per player
#else
extern AvatarInventory gAvatarInventories[2];
#endif

int CreateScene(CCameraMgr* camera, int type, int texture) asm("SceneMgr__CreateScene");
void SetupBanjoCamera(TakBanjoCamera* camera, CActor* target, float height, float radius, float leadDistance) asm("TakBanjoCamera__SetTarget");
TitleScreen* CurrentMenuPage() asm("MenuPage__GetFirst");
int LoadLightGlowTextures(LightGlowSet* glows, const char* database) asm("LightGlowSet__LoadTextures");
int LoadLensFlareTextures(LensFlare* flare, const char* database) asm("LensFlare__LoadTextures");
S32 LoadProjectedTexture(void* shadows, LoadContext* context, const char* name) asm("GroundShadowMgr__LoadModel");
void SetParticleRayCast(int (*cast)(const Vec3f*, const Vec3f*, Vec3f*, Vec3f*, int*, int, int)) asm("ParticleMgr__SetCollideCallback");
int CreateEmitter_WorldInit(const char* effect, Vec3f* pos, Vec3f* vel, int, int, int, int active, int group, int) asm("ParticleEmitter__Create");
void SetupAvatarInput(AvatarInput* input, ControllerMap* map, int enabled, int owned) asm("AvatarInput__Init");
int SetupAvatar(CAvatar* avatar, const char* model, const char* directory, ModelRef* ref, int isPlayer, AvatarInput* input, int index,
                WeaponRegistry* weapons, CCameraMgr* camera) asm("CAvatar__Init");
}

static inline bool HasSplitScreen(int level) {
    return (gLevels[level].flags & LEVEL_SPLIT_SCREEN) || (gLevels[level].flags & LEVEL_SPLIT_SIDE_BY_SIDE);
}

// &gCameraMgr[i], summed as integers with the offset first: the code needs this order.
static inline CCameraMgr* PlayerCamera(int i) {
    char* camera = (char*)(i * sizeof(CCameraMgr));
    camera += (int)gCameraMgr;
    return (CCameraMgr*)camera;
}

static inline View* SceneView(S32 scene) { return &((Scene*)SceneMgr__GetScene(scene))->view; }

extern "C" {
// Loads the two sets of lights and creates a scene for each view.
int CWorld__InitViews(CWorld* self) {
    char path[0x80];
    WorldLighting__Load(&self->lighting[0], CWorld__GetLevelFilePath(self, path, "light"), "light", -1);
    WorldLighting__Apply(&self->lighting[0], 0);
    self->currentLighting = 0;
    WorldLighting__Load(&self->lighting[1], CWorld__GetLevelFilePath(self, path, "light2"), "light2", -1);
    if (self->setup->numPlayers == 2 && HasSplitScreen(self->setup->level)) {
        self->views[0] = CreateScene(&gCameraMgr[0], kSceneScreen, 0);
        self->views[1] = CreateScene(&gCameraMgr[1], kSceneScreen, 0);
        if (gLevels[self->setup->level].flags & LEVEL_SPLIT_SIDE_BY_SIDE) {
            // A bug: this sets the first view twice. No level has the flag.
            View__SetViewportRect(SceneView(self->views[0]), 0.0f, 0.0f, 0.5f, 1.0f);
            View__SetViewportRect(SceneView(self->views[0]), 0.0f, 0.0f, 0.5f, 1.0f);
        } else {
            View__SetViewportRect(SceneView(self->views[0]), 0.0f, 0.0f, 1.0f, 0.5f);
            View__SetViewportRect(SceneView(self->views[1]), 0.0f, 0.5f, 1.0f, 0.5f);
        }
        self->numViews = 2;
        self->setup->numViews = 2;
    } else {
        self->views[0] = CreateScene(&gCameraMgr[0], kSceneScreen, 0);
        self->numViews = 1;
        self->setup->numViews = 1;
    }
    char* tree = dblFindSection(kChunkSceneTree, "1000", gDataPath.database, 0);
    char* volumes = dblFindSection(kChunkPartitionVolumes, "1000", gDataPath.database, 0);
    SceneMgr__SetSceneTree((SceneNode*)tree, (DatabaseTable*)volumes, 0);
    return 1;
}

// Gives every player his cameras and chooses the one the level starts with.
int CWorld__InitCameras(CWorld* self) {
    char* section = "Display";
    self->fieldOfView[0] = gDisplay.fov;
    self->fieldOfView[1] = gDisplay.fov;
    CmdCon__RemoveContext(gConsole, section);
    CConsole__BindFloat(1.0f, gConsole, section, "FieldOfView", &self->fieldOfView[0], 0, 0, -1, 0);
    CConsole__ExecFile(gConsole, section);
    if (self->setup->numPlayers == 2) self->fieldOfView[0] *= 0.8f;
    Gfx__SetFov(self->fieldOfView[0]);
    CmdCon__RemoveContext(gConsole, section);
    for (unsigned i = 0; i < self->setup->numPlayers; i++) {
        PlayerCamera(i)->stack.Add(&self->banjoCameras[i]);
        PlayerCamera(i)->stack.Add(&self->firstPersonCameras[i]);
        PlayerCamera(i)->stack.Add(&self->tetherCameras[i]);
        PlayerCamera(i)->stack.Add(&self->freeCameras[i]);
        PlayerCamera(i)->stack.Add(&self->orbitCameras[i]);
        PlayerCamera(i)->stack.Add(&self->fixedCameras[i]);
        PlayerCamera(i)->stack.Add(&self->generalCameras[i]);
        PlayerCamera(i)->stack.Add(&self->attachedCameras[i]);
        PlayerCamera(i)->stack.Add(&self->spectatorCameras[i]);
        PlayerCamera(i)->stack.Add(&self->linkCameras[i]);
        PlayerCamera(i)->stack.Add(&self->followCameras[i]);
        PlayerCamera(i)->stack.Add(&self->pathCameras[i]);
        PlayerCamera(i)->stack.Add(&self->sidePathCameras[i]);
        PlayerCamera(i)->stack.Add(&self->userCameras[i]);
        PlayerCamera(i)->stack.Add(&self->boardCameras[i]);
        PlayerCamera(i)->stack.Add(&self->flexibleCameras[i]);
        PlayerCamera(i)->stack.Add(&self->stickCameras[i]);
        self->generalCameras[i].SetId(kGeneralCam);
        AttachedCamera__Init(&self->attachedCameras[i], self->players[i]);
        self->freeCameras[i].SetId(kFreeCam);
        self->orbitCameras[i].SetId(kOrbitCam);
        self->orbitCameras[i].target = self->players[i];
        self->orbitCameras[i].offset.Set(0.0f, 0.5f, 0.0f);
        self->orbitCameras[i].pitch = -0.5f;
        self->banjoCameras[i].SetId(kBanjoCam);
        SetupBanjoCamera(&self->banjoCameras[i], self->players[i], 3.0f, 1.0f, 0.0f);
        self->banjoCameras[i].SetStartSide(1);
        self->tetherCameras[i].SetId(kTetherCam);
        self->tetherCameras[i].target = self->players[i];
        self->tetherCameras[i].closest = 3.0f;
        self->tetherCameras[i].minDist = 3.0f;
        self->tetherCameras[i].maxDist = 4.0f;
        self->tetherCameras[i].fullSpeed = 7.0f;
        self->tetherCameras[i].eyeHeight = 1.0f;
        self->tetherCameras[i].lookHeight = 0.5f;
        self->followCameras[i].SetId(kFollowCam);
        self->followCameras[i].target = self->players[i];
        FollowCamera__Reset(&self->followCameras[i]);
        self->pathCameras[i].SetId(kPathCam);
        PathCamera__GoToEnd(&self->pathCameras[i]);
        self->sidePathCameras[i].SetId(kSidePathCam);
        self->userCameras[i].SetId(kUserCam);
        self->userCameras[i].player = self->players[i];
        self->boardCameras[i].SetId(kBoardCam);
        self->boardCameras[i].target = self->players[i];
        self->spectatorCameras[i].SetId(kSpectatorCam);
        SpectatorCamera__SetTarget(&self->spectatorCameras[i], self->players[i]);
        self->stickCameras[i].SetId(kStickCam);
        self->stickCameras[i].player = self->players[i];
        self->firstPersonCameras[i].player = self->players[i];
        self->firstPersonCameras[i].SetId(k1stPersonCam);
        self->fixedCameras[i].SetId(kFixedCam);
        self->linkCameras[i].SetId(kLinkCam);
        self->flexibleCameras[i].SetId(kFlexibleCam);
        self->cameraMode = kFollowCam;
        self->unk_386C = 0;
        FlexibleCamera__RemoveBehaviors(&self->flexibleCameras[i], kFCBAll, 0.0f);
        switch (self->setup->level) {
        case LEVEL_ST1RR1:
        case LEVEL_ST1RR2:
        case LEVEL_ST2RR3:
        case LEVEL_D_KUALIFIER:
        case LEVEL_D_KRASHKOURSE:
            self->cameraMode = kFlexibleCam;
            FlexibleCamera__AddWeightedBehavior(&self->flexibleCameras[i], kFCBUp, new FCB_GroundNormal(self->players[i]), 1.0f, 0.0f);
            FlexibleCamera__AddWeightedBehavior(&self->flexibleCameras[i], kFCBUpSmooth, new FCB_MassMovement(0.06f, 0.9f, 1.8f), 1.0f, 0.0f);
            FlexibleCamera__AddWeightedBehavior(&self->flexibleCameras[i], kFCBEyeCollide, new FCB_CollisionSphere(0.5f), 1.0f, 0.0f);
            FlexibleCamera__AddWeightedBehavior(&self->flexibleCameras[i], kFCBLookSmooth, new FCB_MassMovement(0.1f, 0.9f, 1.0f), 1.0f, 0.0f);
            FlexibleCamera__AddWeightedBehavior(&self->flexibleCameras[i], kFCBEyeSmooth, new FCB_MassMovement(0.1f, 0.8f, 1.0f), 1.0f, 0.0f);
            FlexibleCamera__AddWeightedBehavior(&self->flexibleCameras[i], kFCBEyeFinal10, new FCB_DoubleCollisionSphere(1.0f, 2.1f, 0.75f), 1.0f, 0.0f);
            FlexibleCamera__AddWeightedBehavior(&self->flexibleCameras[i], kFCBEye, new FCB_LineOfSite(2.0f, 0.0f), 0.5f, 0.0f);
            // fall through
        case LEVEL_ANMLPZZL:
            FlexibleCamera__AddWeightedBehavior(&self->flexibleCameras[i], kFCBAnchor, new FCB_ActorPosition(self->players[i]), 1.0f, 0.0f);
            FlexibleCamera__AddWeightedBehavior(&self->flexibleCameras[i], kFCBLook, new FCB_SplineBased("target", 12.0f), 1.0f, 0.0f);
            {
                FCB_SplineBased* eye = new FCB_SplineBased;
                eye->name = "camera";
                eye->lead = -2.0f;
                FlexibleCamera__AddWeightedBehavior(&self->flexibleCameras[i], kFCBEye, eye, 0.5f, 0.0f);
            }
            break;
        case LEVEL_D_SNOW:
        case LEVEL_D_SANDAIR:
        case LEVEL_D_SNOWTRICK:
            self->cameraMode = kBoardCam;
            break;
        case LEVEL_D_VINE:
            self->cameraMode = kStickCam;
            break;
        case LEVEL_INTRO:
            switch (self->setup->state) {
            case SETUP_MAIN_MENU:
                self->cameraMode = kFollowCam;
                if (CurrentMenuPage()) CurrentMenuPage()->OnStateChanged();
                break;
            case SETUP_TITLE:
                self->cameraMode = kFollowCam;
                break;
            case SETUP_LEVEL:
                self->cameraMode = kFollowCam;
                break;
            }
            break;
        case LEVEL_ST2RWA:
        case LEVEL_ST2RWB:
        case LEVEL_ST2RWC:
            self->cameraMode = kFollowCam;
            break;
        default:
            self->cameraMode = kFollowCam;
            break;
        }
        self->cameraUnderWater = self->unk_386C;
        PlayerCamera(i)->SetMode(self->cameraMode);
        CAvatar__EnableControl(self->players[i], 1);
    }
    CameraLOD__Initialize(&self->actorLod, gCameraMgr, "ActorLOD");
    if (self->setup->numViews == 2) CameraLOD__SetCamera(&self->actorLod, 1, &gCameraMgr[1]);
    MeshLOD__Initialize(&gMeshLod, self->setup->numViews, "MeshLOD");
    MeshLOD__SetView(&gMeshLod, 0, &gCameraMgr->view);
    if (self->setup->numViews == 2) MeshLOD__SetView(&gMeshLod, 1, &gCameraMgr[1].view);
    return 1;
}

// Sets the gravity and gives the pairs of surfaces their records.
int CWorld__InitPhysics(CWorld*) {
    Vec3f gravity(0.0f, -9.81f, 0.0f);
    Physics__SetGravity(gravity);
    TableSet__AddRecord(gSurfaceMaterials, &gSurfSurfRecord);
    TableSet__AddRecord(gSurfaceMaterials, &gCollPartRecord);
    return 1;
}

// Creates the tracks in snow, light glows, particles, lens flare, projected shadows, decals, leaves and water.
int CWorld__LoadEffects(CWorld* self) {
    char path[0x100];
    gTireTracks = 0;
    int level = self->setup->level;
    int hasTracks = (gLevels[level].flags & LEVEL_TRACKS) != 0;
    switch (level) {
    case LEVEL_D_SNOW:
    case LEVEL_D_SANDAIR:
    case LEVEL_D_SNOWTRICK:
        hasTracks = 1;
    }
    if (hasTracks) {
        gTireTracks = TireTrackMgr__Construct((TireTrackMgr*)::operator new(sizeof(TireTrackMgr)));
        TireTrackMgr__SetSizes(gTireTracks, 0.025f, 0.07f, 8.0f, 2);
        TireTrackMgr__SetMaxPieces(gTireTracks, 30);
        TireTrackMgr* tracks = gTireTracks;
        tracks->unk_24 = 40.0f;
        TireTrackMgr__AddSet(tracks, "miscobj\\snowtrak.dbl", 1.0f);
    }
    LoadLightGlowTextures(&self->lightGlows, "Flares\\flares.dbl");
    CWorld__GetLevelPath(self, path);
    strcat(path, CWorld__GetLevelDir(self));
    LightGlowSet__Load(&self->lightGlows, gDataPath.database, 0);
    LevelObjectList__Add(&self->levelObjects, &self->lightGlows);
    const char* name = gLevels[self->setup->level].name;
    if (strcasecmp(name, "none")) {
        char particles[0x40];
        strcpy(particles, "particles\\");
        strcat(particles, name);
        strcat(particles, "Particles");
        strcat(particles, ".dbl");
        ParticleMgr__LoadLibrary(particles);
        switch (self->setup->level) {
        case LEVEL_D_MUMMY:
        case LEVEL_D_FRENZY:
        case LEVEL_D_SKEE:
        case LEVEL_D_FLEA:
            ParticleMgr__LoadLibrary("particles\\Tak2DinkyGame.dbl");
            break;
        case LEVEL_D_ARENA:
            ParticleMgr__LoadLibrary("particles\\Tak2Nights.dbl");
            break;
        case LEVEL_D_DART:
            ParticleMgr__LoadLibrary("particles\\D_MummyParticles.dbl");
            break;
        case LEVEL_D_TMPL:
            ParticleMgr__LoadLibrary("particles\\Tak2DinkyTempParticles.dbl");
            break;
        case LEVEL_D_KUALIFIER:
            ParticleMgr__LoadLibrary("particles\\St1RR1Particles.dbl");
            break;
        case LEVEL_D_KRASHKOURSE:
            ParticleMgr__LoadLibrary("particles\\St1RR2Particles.dbl");
            break;
        case LEVEL_FINAL:
            ParticleMgr__LoadLibrary("particles\\Tak2FFFFightParticles.dbl");
            ParticleMgr__LoadLibrary("particles\\Tak2Nights.dbl");
            break;
        case LEVEL_ST1N3:
            dblLoad("worlds\\d_phnx\\meters.dbl", 0, 0);
            // fall through
        case LEVEL_ST1N1:
        case LEVEL_ST1N2:
        case LEVEL_ST1N4:
        case LEVEL_DRMTWR:
        case LEVEL_ST2RWC:
        case LEVEL_DRMFORT:
            ParticleMgr__LoadLibrary("particles\\Tak2Nights.dbl");
            break;
        }
    }
    SetParticleRayCast(Collision__CastSegment);
    Projection__Set(gDisplay.fov, 1.3333334f, gDisplay.nearZ, gDisplay.farZ);
    CWorld__GetLevelFilePath(self, path, "flare");
    strcat(path, ".var");
    if (File__Exists_801B8BE8(path)) LoadLensFlareTextures(&self->lensFlare, "miscobj\\flare.dbl");
    LensFlare__ExecuteScript(&self->lensFlare, CWorld__GetLevelFilePath(self, path, "flare"), 0, 0);
    LevelObjectList__Add(&self->levelObjects, &self->lensFlare);
    CWorld__CreateEmitters(self);
    CWorld__LookUpWindData(self);
    GroundShadowMgr* shadows = new GroundShadowMgr;
    gShadows = shadows;
    GroundShadowMgr__Init(shadows);
    self->squareShadowTexture = LoadProjectedTexture(gShadows, &gDataPath, "miscobj\\sqarshad");
    self->shadowTexture = LoadProjectedTexture(gShadows, &gDataPath, "miscobj\\shadow");
    GroundDecalMgr* decals = GroundDecalMgr__Construct((GroundDecalMgr*)::operator new(sizeof(GroundDecalMgr)));
    gGroundDecals = decals;
    GroundDecalMgr__Init(decals);
    LeafSystem* leaves = LeafSystem__Construct((LeafSystem*)::operator new(sizeof(LeafSystem)));
    gLeafSystem = leaves;
    LeafSystem__Init(leaves);
    gWater = new CWaterMgr;
    gSplashes = Water__Construct((CSplashMgr*)::operator new(sizeof(CSplashMgr)));
    CWorld__SetScreenEffect(gLevels[self->setup->level].screenEffect);
    return 1;
}

// Creates the particle emitters of the level database.
void CWorld__CreateEmitters(CWorld*) {
    int group = Database__GetParticleGroup(gDataPath.database);
    DatabaseTable* table = (DatabaseTable*)dblFindSection(kChunkEmitters, "1000", gDataPath.database, 0);
    if (table) {
        for (int i = 0; i < table->count; i++) {
            LevelEmitter* def = (LevelEmitter*)dblGetItem(table, i);
            if (!def->disabled) {
                char* effect = def->effect;
                int emitter = CreateEmitter_WorldInit(effect, &def->pos, 0, 0, 0, 0, 1, group, -1);
                char* pathName = (char*)def + (strlen(effect) + 0x25);      // behind the end of effect
                if (*pathName) {
                    Path* path = PathManager__FindPath(GetPathMgr(), pathName, PathManager::kAllGroups);
                    if (path) Emitter__SetPath(emitter, path);
                }
                Emitter__SetDistances(emitter, def->nearDist, def->farDist);
            }
        }
    }
}

// Looks up two things of the level database and does nothing with them.
void CWorld__LookUpWindData(CWorld*) {
    Database__GetWindGroup(gDataPath.database);
    dblFindSection(kChunk91, "1000", gDataPath.database, 0);
}
}

// Gives a player the controller with his number if there is one.
static inline void AssignController(int player) {
    ControllerMap* controls = (ControllerMap*)ControllerMap__Get(player);
    if (gInput->HasDevice(player)) {
        InputDevice* device = gInput->GetPlayerDevice(player);
        ControllerMap__SetDevice(controls, device);
        device->stickIsDpad = 1;
    } else
        ControllerMap__SetDevice(controls, 0);
}

extern "C" {
// Connects the controllers with the players. The third and fourth are always connected.
int CWorld__InitControllers(CWorld* self) {
    AssignController(0);
    if (self->setup->numPlayers > 1) AssignController(1);
    int on = 1;
    InputDevice* device = gInput->GetPlayerDevice(2);
    ControllerMap__SetDevice((ControllerMap*)ControllerMap__Get(2), device);
    device->stickIsDpad = on;
    device = gInput->GetPlayerDevice(3);
    ControllerMap__SetDevice((ControllerMap*)ControllerMap__Get(3), device);
    device->stickIsDpad = on;
    return 1;
}

// Creates the next player, or an extra character that is not played.
int CWorld__CreatePlayer(CWorld* self, int character, int isPlayer) {
    char directory[0x100];
    char model[0x80];
    const char* name = gPlayerModelNames[character];
    strcpy(directory, "players\\");
    strcat(directory, "dave");
    LoadContext__PushPath(&gDataPath, directory);
    model[0] = 0;
    strcat(model, name);
    ModelRef ref;
    if (strcasecmp(model, "dave") == 0) ref = *CGameMgr__GetGuiseModel(gGame);
    else ref = *LoadContext__LoadModel(&gDataPath, model, 0, 0);
    self->playerModels[self->numPlayerModels] = new ModelRef;
    *self->playerModels[self->numPlayerModels] = ref;
    AvatarInput* input = AvatarInput__ctor(new AvatarInput);
    SetupAvatarInput(input, ControllerMap__Get(self->numPlayers), 1, 1);
    self->players[self->numPlayers] = new CAvatar(&gAvatarInventories[self->numPlayers]);
    SetupAvatar(self->players[self->numPlayers], model, directory, &ref, isPlayer, input, self->numPlayers, &self->weapons,
                &gCameraMgr[self->numPlayers]);
    if (gWorld->GetLevel() == LEVEL_D_FROGGER) {
        AvatarInventory__AddItem(self->players[self->numPlayers]->inventory, AVATAR_ITEM_FROG, 0, 1.0f);
        self->players[self->numPlayers]->inventory->levelGuise = AVATAR_ITEM_FROG;
    }
    // Item 6 are the bolas.
    if (CPersistentData__GetInt(&gGame->persistentData, "bolas") ||
        (gWorld->GetLevel() > LEVEL_ST1D2 && gWorld->GetLevel() <= LEVEL_FINAL) ||
        gWorld->GetLevel() == LEVEL_HOLONED || gWorld->GetLevel() == LEVEL_HOLOLAING || gWorld->GetLevel() == LEVEL_HOLOCHRIS)
        AvatarInventory__AddItem(self->players[self->numPlayers]->inventory, 6, 0, 1.0f);
    CAvatar__SetPowerLevel(self->players[self->numPlayers], gLevels[self->setup->level].avatarLevel);
    CAvatar__PlaceAt(self->players[self->numPlayers], &self->startPos[self->numPlayers], self->startRot[self->numPlayers]);
    CAvatar__SetStart(self->players[self->numPlayers], self->startPos[self->numPlayers], self->startRot[self->numPlayers]);
    LoadContext__PopPath(&gDataPath);
    self->players[self->numPlayers]->deleteWhenUnlisted = 1;
    Cast__AddProtagonist(gActorMgr, self->players[self->numPlayers]);
    self->numPlayerModels++;
    self->numPlayers++;
    return 1;
}

// Changes the mode of the game clock and notes the speed that this gives. An inline function gives other code.
#define SET_GAME_SPEED(mode, steps, speed) do { \
        Clock* clock = &gTime; \
        clock->LeaveMode(); \
        clock->EnterMode(mode, steps); \
        self->currentGameSpeed = speed; \
    } while (0)

// Applies a new gameSpeed, rounded to a power of two from 1/16 to 16 or to 0, and a new smoothing.
void CWorld__UpdateGameSpeed(CWorld* self) {
    if (self->gameSpeed != self->currentGameSpeed) {
        if (self->gameSpeed < 0.03125f) SET_GAME_SPEED(Clock::kPaused, 0, 0.0f);
        else if (self->gameSpeed < 0.09375f) SET_GAME_SPEED(Clock::kSlow, 4, 0.0626f);      // sic, not 0.0625
        else if (self->gameSpeed < 0.1875f) SET_GAME_SPEED(Clock::kSlow, 3, 0.125f);
        else if (self->gameSpeed < 0.375f) SET_GAME_SPEED(Clock::kSlow, 2, 0.25f);
        else if (self->gameSpeed < 0.75f) SET_GAME_SPEED(Clock::kSlow, 1, 0.5f);
        else if (self->gameSpeed < 1.5f) SET_GAME_SPEED(Clock::kNormal, 0, 1.0f);
        else if (self->gameSpeed < 3.0f) SET_GAME_SPEED(Clock::kFast, 1, 2.0f);
        else if (self->gameSpeed < 6.0f) SET_GAME_SPEED(Clock::kFast, 2, 4.0f);
        else if (self->gameSpeed < 12.0f) SET_GAME_SPEED(Clock::kFast, 3, 8.0f);
        else SET_GAME_SPEED(Clock::kFast, 4, 16.0f);
        self->gameSpeed = self->currentGameSpeed;
    }
    if (self->smoothing != self->currentSmoothing) {
        Clock* clock = &gTime;
        clock->SetSmoothing(self->smoothing);
        self->smoothing = self->currentSmoothing = clock->smoothNew;
    }
}

#ifdef WHOLE_UNIT
// The numbers of a function that nothing used; the code is a guess.
void CWorld__Dropped1(CWorld* self) {
    if (self->gameSpeed != 0.0f) self->gameSpeed = 0.0f;
    else self->gameSpeed = 1.0f;
}
#endif
}

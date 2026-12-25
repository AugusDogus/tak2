// Start of a level (CWorld): views, cameras, gravity, effects, controllers and players. The speed of the game is at the end.
#define OWNS_80066D60
#include "game/functions.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/effect.h"
#include "game/engine.h"
#include "game/files.h"
#include "game/gfx.h"
#include "game/level.h"
#include "game/light.h"
#include "game/model.h"
#include "game/path.h"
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
extern void* gShadows;                  // manager of the projected ground shadows
extern const char* lbl_8039A314[];      // model names of the characters
extern AvatarInventory lbl_803C57EC[2]; // per player
extern char lbl_803E0300[];             // second record of the surface pairs

int CreateScene(CCameraMgr* camera, int type, int texture) asm("fn_8029A7A4");
void SetupBanjoCamera(TakBanjoCamera* camera, CActor* target, float height, float radius, float leadDistance) asm("fn_80101320");
TitleScreen* CurrentMenuPage() asm("fn_8005F8AC");
void SetupCameraLOD(CameraLOD* lod, CCameraMgr* camera, const char* settings) asm("fn_801CD4A8");
void SetLODCamera(CameraLOD* lod, int index, CCameraMgr* camera) asm("CameraLOD__SetCamera");
void SetupMeshLOD(MeshLOD* lod, int numViews, const char* settings) asm("MeshLOD__Initialize");
void SetMeshLODView(MeshLOD* lod, int index, CCameraMgr* camera) asm("fn_802809E4");
int AddTireTrackSet(TireTrackMgr* tracks, const char* database, float scale) asm("fn_802F6EB4");
int LoadLightGlowTextures(LightGlowSet* glows, const char* database) asm("fn_802EC59C");
int CreateLightGlows(LightGlowSet* glows, DatabaseFile* database, int) asm("fn_802EC5F4");
int LoadLensFlareTextures(LensFlare* flare, const char* database) asm("fn_802F2118");
S32 LoadProjectedTexture(void* shadows, LoadContext* context, const char* name) asm("Render__CreateObjectFromDbl");
void SetParticleRayCast(int (*cast)(const Vec3f*, const Vec3f*, Vec3f*, Vec3f*, int*, int, int)) asm("fn_8028D3B8");
PathManager* PathMgr() asm("GetPathMgr");
int SetEmitterPath(int emitter, int path) asm("fn_80294F60");
int CreateEmitter(const char* effect, Vec3f* pos, Vec3f* vel, int, int, int, int active, int group, int) asm("ParticleEmitter_Create");
void SetControllerDevice(char* map, InputDevice* device) asm("fn_80053FEC");
ModelRef* LoadActorModel(LoadContext* context, const char* name, int, int) asm("fn_801CB364");
AvatarInput* AvatarInput_ctor(AvatarInput* input) asm("fn_8011992C");
void SetupAvatarInput(AvatarInput* input, char* map, int enabled, int owned) asm("fn_8011994C");
int SetupAvatar(CAvatar* avatar, const char* model, const char* directory, ModelRef* ref, int isPlayer, AvatarInput* input, int index,
                WeaponRegistry* weapons, CCameraMgr* camera) asm("fn_8010B368");

char* fn_80067FA8(CWorld* self, char* path);
char* fn_80068070(CWorld* self, char* path, const char* file);
char* CWorld_GetLevelDir(CWorld* self);
void fn_8006A448(CWorld* self);
void fn_8006A560(CWorld* self);
}

inline FCB_CollisionSphere::FCB_CollisionSphere(float r) {
    radius = r;
    noCollide = CSurfaceTable_FindType(gSurfaces, "CamNoCollide", -1);
}

inline FCB_DoubleCollisionSphere::FCB_DoubleCollisionSphere(float r, float outer, float push) : FCB_CollisionSphere(r) {
    outerRadius = outer;
    outerPush = push;
}

static inline bool HasSplitScreen(int level) {
    return (gLevels[level].flags & LEVEL_SPLIT_SCREEN) || (gLevels[level].flags & LEVEL_SPLIT_SIDE_BY_SIDE);
}

// The offset has to come first in the sum for the code to come out right.
static inline CCameraMgr* PlayerCamera(int i) {
    char* camera = (char*)(i * sizeof(CCameraMgr));
    camera += (int)gCameraMgr;
    return (CCameraMgr*)camera;
}

static inline View* SceneView(S32 scene) { return &((Scene*)fn_8029ABE0(scene))->view; }

extern "C" {
// Loads the two sets of lights and creates a scene for each view.
int fn_80068928(CWorld* self) {
    char path[0x80];
    fn_802F79BC((char*)&self->lighting[0], fn_80068070(self, path, "light"), "light", -1);
    fn_802F7BEC((char*)&self->lighting[0], 0);
    self->currentLighting = 0;
    fn_802F79BC((char*)&self->lighting[1], fn_80068070(self, path, "light2"), "light2", -1);
    if (self->setup->numPlayers == 2 && HasSplitScreen(self->setup->level)) {
        self->views[0] = CreateScene(&gCameraMgr[0], kSceneScreen, 0);
        self->views[1] = CreateScene(&gCameraMgr[1], kSceneScreen, 0);
        if (gLevels[self->setup->level].flags & LEVEL_SPLIT_SIDE_BY_SIDE) {
            // Sets the first view twice, as in the original. No level has this flag.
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
    fn_8029ACC0(tree, volumes, 0);
    return 1;
}

// Gives every player his cameras and chooses the one the level starts with.
int fn_80068B68(CWorld* self) {
    char* section = "Display";
    self->fieldOfView = gScreenWidth.fov;
    self->previousFieldOfView = gScreenWidth.fov;
    fn_801C1D78(gConsole, section);
    CConsole_BindFloat(1.0f, gConsole, section, "FieldOfView", &self->fieldOfView, 0, 0, -1, 0);
    CConsole_ExecFile(gConsole, section);
    if (self->setup->numPlayers == 2) self->fieldOfView *= 0.8f;
    fn_802B3F2C(self->fieldOfView);
    fn_801C1D78(gConsole, section);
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
        fn_80100168(&self->attachedCameras[i], self->players[i]);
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
        fn_800FC350(&self->followCameras[i]);
        self->pathCameras[i].SetId(kPathCam);
        fn_800FF80C((char*)&self->pathCameras[i]);
        self->sidePathCameras[i].SetId(kSidePathCam);
        self->userCameras[i].SetId(kUserCam);
        self->userCameras[i].player = self->players[i];
        self->boardCameras[i].SetId(kBoardCam);
        self->boardCameras[i].target = self->players[i];
        self->spectatorCameras[i].SetId(kSpectatorCam);
        fn_80102178(&self->spectatorCameras[i], self->players[i]);
        self->stickCameras[i].SetId(kStickCam);
        self->stickCameras[i].player = self->players[i];
        self->firstPersonCameras[i].player = self->players[i];
        self->firstPersonCameras[i].SetId(k1stPersonCam);
        self->fixedCameras[i].SetId(kFixedCam);
        self->linkCameras[i].SetId(kLinkCam);
        self->flexibleCameras[i].SetId(kFlexibleCam);
        self->cameraMode = kFollowCam;
        self->unk_386C = 0;
        fn_80106D1C(&self->flexibleCameras[i], kFCBAll, 0.0f);
        switch (self->setup->level) {
        case LEVEL_ST1RR1:
        case LEVEL_ST1RR2:
        case LEVEL_ST2RR3:
        case LEVEL_D_KUALIFIER:
        case LEVEL_D_KRASHKOURSE:
            self->cameraMode = kFlexibleCam;
            fn_80106BA0(&self->flexibleCameras[i], kFCBUp, new FCB_Behavior_36B148(self->players[i]), 1.0f, 0.0f);
            fn_80106BA0(&self->flexibleCameras[i], kFCBUpSmooth, new FCB_MassMovement(0.06f, 0.9f, 1.8f), 1.0f, 0.0f);
            fn_80106BA0(&self->flexibleCameras[i], kFCBEyeCollide, new FCB_CollisionSphere(0.5f), 1.0f, 0.0f);
            fn_80106BA0(&self->flexibleCameras[i], kFCBLookSmooth, new FCB_MassMovement(0.1f, 0.9f, 1.0f), 1.0f, 0.0f);
            fn_80106BA0(&self->flexibleCameras[i], kFCBEyeSmooth, new FCB_MassMovement(0.1f, 0.8f, 1.0f), 1.0f, 0.0f);
            fn_80106BA0(&self->flexibleCameras[i], kFCBEyeFinal10, new FCB_DoubleCollisionSphere(1.0f, 2.1f, 0.75f), 1.0f, 0.0f);
            fn_80106BA0(&self->flexibleCameras[i], kFCBEye, new FCB_LineOfSite(2.0f, 0.0f), 0.5f, 0.0f);
            // fall through
        case LEVEL_ANMLPZZL:
            fn_80106BA0(&self->flexibleCameras[i], kFCBAnchor, new FCB_Behavior_36E7E8(self->players[i]), 1.0f, 0.0f);
            fn_80106BA0(&self->flexibleCameras[i], kFCBLook, new FCB_SplineBased("target", 12.0f), 1.0f, 0.0f);
            {
                FCB_SplineBased* eye = new FCB_SplineBased;
                eye->name = "camera";
                eye->lead = -2.0f;
                fn_80106BA0(&self->flexibleCameras[i], kFCBEye, eye, 0.5f, 0.0f);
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
                if (CurrentMenuPage()) CurrentMenuPage()->TitleScreen_v126();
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
        fn_8010F108(self->players[i], 1);
    }
    SetupCameraLOD(&self->actorLod, gCameraMgr, "ActorLOD");
    if (self->setup->numViews == 2) SetLODCamera(&self->actorLod, 1, &gCameraMgr[1]);
    SetupMeshLOD(&lbl_803D61C4, self->setup->numViews, "MeshLOD");
    SetMeshLODView(&lbl_803D61C4, 0, gCameraMgr);
    if (self->setup->numViews == 2) SetMeshLODView(&lbl_803D61C4, 1, &gCameraMgr[1]);
    return 1;
}

// Sets the gravity and gives the pairs of surfaces their records.
int fn_80069F40() {
    Vec3f gravity(0.0f, -9.81f, 0.0f);
    Physics__SetGravity(gravity);
    fn_801CEB18((char*)gSurfaceMaterials, (char*)&lbl_803D3C58);
    fn_801CEB18((char*)gSurfaceMaterials, lbl_803E0300);
    return 1;
}

// Creates the tracks in snow, light glows, particles, lens flare, projected shadows, decals, leaves and water.
int CWorld_LoadEffects(CWorld* self) {
    char path[0x100];
    gTracks = 0;
    int level = self->setup->level;
    int hasTracks = (gLevels[level].flags & LEVEL_TRACKS) != 0;
    switch (level) {
    case LEVEL_D_SNOW:
    case LEVEL_D_SANDAIR:
    case LEVEL_D_SNOWTRICK:
        hasTracks = 1;
    }
    if (hasTracks) {
        gTracks = (TireTrackMgr*)fn_802F6A88(::operator new(sizeof(TireTrackMgr)));
        fn_802F6E3C((char*)gTracks, 0.025f, 0.07f, 8.0f, 2);
        fn_802F6E98(gTracks, 30);
        TireTrackMgr* tracks = gTracks;
        tracks->unk_24 = 40.0f;
        AddTireTrackSet(tracks, "miscobj\\snowtrak.dbl", 1.0f);
    }
    LoadLightGlowTextures(&self->lightGlows, "Flares\\flares.dbl");
    fn_80067FA8(self, path);
    strcat(path, CWorld_GetLevelDir(self));
    CreateLightGlows(&self->lightGlows, gDataPath.database, 0);
    LevelObjectList__Add(&self->levelObjects, &self->lightGlows);
    const char* name = gLevels[self->setup->level].name;
    if (strcasecmp(name, "none")) {
        char particles[0x40];
        strcpy(particles, "particles\\");
        strcat(particles, name);
        strcat(particles, "Particles");
        strcat(particles, ".dbl");
        fn_8028C864(particles);
        switch (self->setup->level) {
        case LEVEL_D_MUMMY:
        case LEVEL_D_FRENZY:
        case LEVEL_D_SKEE:
        case LEVEL_D_FLEA:
            fn_8028C864("particles\\Tak2DinkyGame.dbl");
            break;
        case LEVEL_D_DART:
            fn_8028C864("particles\\D_MummyParticles.dbl");
            break;
        case LEVEL_D_TMPL:
            fn_8028C864("particles\\Tak2DinkyTempParticles.dbl");
            break;
        case LEVEL_D_KUALIFIER:
            fn_8028C864("particles\\St1RR1Particles.dbl");
            break;
        case LEVEL_D_KRASHKOURSE:
            fn_8028C864("particles\\St1RR2Particles.dbl");
            break;
        case LEVEL_FINAL:
            fn_8028C864("particles\\Tak2FFFFightParticles.dbl");
            // fall through
        case LEVEL_D_ARENA:
            fn_8028C864("particles\\Tak2Nights.dbl");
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
            fn_8028C864("particles\\Tak2Nights.dbl");
            break;
        }
    }
    SetParticleRayCast(fn_801832AC);
    fn_802F55DC(gScreenWidth.fov, 1.3333334f, gScreenWidth.nearZ, gScreenWidth.farZ);
    fn_80068070(self, path, "flare");
    strcat(path, ".var");
    if (fn_801B8BE8(path)) LoadLensFlareTextures(&self->lensFlare, "miscobj\\flare.dbl");
    LensFlare__ExecuteScript((char*)&self->lensFlare, fn_80068070(self, path, "flare"), 0, 0);
    LevelObjectList__Add(&self->levelObjects, &self->lensFlare);
    fn_8006A448(self);
    fn_8006A560(self);
    void* shadows = Render__Construct(::operator new(0x20));
    gShadows = shadows;
    fn_802E8038((char*)shadows);
    self->squareShadowTexture = LoadProjectedTexture(gShadows, &gDataPath, "miscobj\\sqarshad");
    self->shadowTexture = LoadProjectedTexture(gShadows, &gDataPath, "miscobj\\shadow");
    GroundDecalMgr* decals = (GroundDecalMgr*)GroundDecalMgr__Construct(::operator new(sizeof(GroundDecalMgr)));
    gWorldFx40 = decals;
    fn_802EC010((char*)decals);
    LeafSystem* leaves = (LeafSystem*)LeafSystem__Construct(::operator new(sizeof(LeafSystem)));
    gWorldFx612 = leaves;
    fn_802EE720((char*)leaves);
    gWater = (CWaterMgr*)fn_802DC628(::operator new(sizeof(CWaterMgr)));
    gSplashes = (CSplashMgr*)Water__Construct((char*)::operator new(sizeof(CSplashMgr)));
    fn_8006DB70(gLevels[self->setup->level].screenEffect);
    return 1;
}

// Creates the particle emitters of the level database.
void fn_8006A448(CWorld*) {
    int group = fn_80275084((char*)gDataPath.database);
    DatabaseTable* table = (DatabaseTable*)dblFindSection(kChunkEmitters, "1000", gDataPath.database, 0);
    if (table) {
        for (int i = 0; i < table->count; i++) {
            LevelEmitter* def = (LevelEmitter*)dblGetItem(table, i);
            if (!def->disabled) {
                char* effect = def->effect;
                int emitter = CreateEmitter(effect, &def->pos, 0, 0, 0, 0, 1, group, -1);
                char* pathName = (char*)def + (strlen(effect) + 0x25);      // behind the end of effect
                if (*pathName) {
                    int path = PathManager__FindPath(PathMgr(), pathName, -1);
                    if (path) SetEmitterPath(emitter, path);
                }
                fn_80294F9C(emitter, def->nearDist, def->farDist);
            }
        }
    }
}

// Looks up two things of the level database and does nothing with them.
void fn_8006A560(CWorld*) {
    fn_8027506C(gDataPath.database);
    dblFindSection(kChunk91, "1000", gDataPath.database, 0);
}
}

// Gives a player the controller with his number if there is one.
static inline void AssignController(int player) {
    char* controls = fn_80053F68(player);
    if (gInput->HasDevice(player)) {
        InputDevice* device = gInput->GetPlayerDevice(player);
        SetControllerDevice(controls, device);
        device->stickIsDpad = 1;
    } else
        SetControllerDevice(controls, 0);
}

extern "C" {
// Connects the controllers with the players. The third and fourth are always connected.
int fn_8006A5AC(CWorld* self) {
    AssignController(0);
    if (self->setup->numPlayers > 1) AssignController(1);
    int on = 1;
    InputDevice* device = gInput->GetPlayerDevice(2);
    SetControllerDevice(fn_80053F68(2), device);
    device->stickIsDpad = on;
    device = gInput->GetPlayerDevice(3);
    SetControllerDevice(fn_80053F68(3), device);
    device->stickIsDpad = on;
    return 1;
}

// Creates the next player, or an extra character that is not played.
int fn_8006A754(CWorld* self, int character, int isPlayer) {
    char directory[0x100];
    char model[0x80];
    const char* name = lbl_8039A314[character];
    strcpy(directory, "players\\");
    strcat(directory, "dave");
    LoadContext__PushPath(&gDataPath, directory);
    model[0] = 0;
    strcat(model, name);
    ModelRef ref;
    if (strcasecmp(model, "dave") == 0) ref = *(ModelRef*)fn_80053F38((char*)gGame);
    else ref = *LoadActorModel(&gDataPath, model, 0, 0);
    self->playerModels[self->numPlayerModels] = (LoadedModel*)new ModelRef;
    *(ModelRef*)self->playerModels[self->numPlayerModels] = ref;
    AvatarInput* input = AvatarInput_ctor(new AvatarInput);
    SetupAvatarInput(input, fn_80053F68(self->numPlayers), 1, 1);
    self->players[self->numPlayers] = new CAvatar(&lbl_803C57EC[self->numPlayers]);
    SetupAvatar(self->players[self->numPlayers], model, directory, &ref, isPlayer, input, self->numPlayers, &self->weapons,
                &gCameraMgr[self->numPlayers]);
    if (gWorld->GetLevel() == LEVEL_D_FROGGER) {
        fn_8011B9B8(self->players[self->numPlayers]->inventory, AVATAR_ITEM_FROG, 0, 1.0f);
        self->players[self->numPlayers]->inventory->unk_208 = AVATAR_ITEM_FROG;
    }
    // Item 6 are the bolas.
    if (CPersistentData_GetInt((char*)&gGame->persistentData, "bolas") ||
        (gWorld->GetLevel() > LEVEL_ST1D2 && gWorld->GetLevel() <= LEVEL_FINAL) ||
        gWorld->GetLevel() == LEVEL_HOLONED || gWorld->GetLevel() == LEVEL_HOLOLAING || gWorld->GetLevel() == LEVEL_HOLOCHRIS)
        fn_8011B9B8(self->players[self->numPlayers]->inventory, 6, 0, 1.0f);
    fn_801198E4((char*)self->players[self->numPlayers], gLevels[self->setup->level].avatarLevel);
    fn_80111894(self->players[self->numPlayers], &self->startPos[self->numPlayers], self->startRot[self->numPlayers]);
    fn_8011873C((char*)self->players[self->numPlayers], self->startPos[self->numPlayers], self->startRot[self->numPlayers]);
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
void fn_8006AAA8(CWorld* self) {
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
}

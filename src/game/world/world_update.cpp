// The frame of a running level (CWorld): update, volume fades, events, field of view, level data, leaving and pausing.
#define OWNS_80066D60
#include "game/functions.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/effect.h"
#include "game/engine.h"
#include "game/files.h"
#include "game/gfx.h"
#include "game/level.h"
#include "game/light.h"
#include "game/path.h"
#include "game/query.h"
#include "game/sound.h"
#include "game/water.h"
#include "game/world.h"

// Nearest hit of a segment with a water surface.
struct WaterHit {
    Vec3f pos;
    Vec3f normal;
    WaterMesh* mesh;
    F32 t;
};
SIZE_CHECK(WaterHit, 0x20);

enum {
    kActionFollowCameraTest = 18,       // for FollowCamera; the function it calls is empty
    kNoFrame = 0x7FFFFFFF
};

// Events of the world. The names are descriptive.
enum {
    EVENT_FIELD_OF_VIEW = EVENT_TO_GAME | 0x05,
    EVENT_RESET_VIEW = EVENT_TO_GAME | 0x28,
    EVENT_END_WORLD = EVENT_TO_GAME | 0x3A,
    EVENT_AVATAR_RESET = EVENT_TO_GAME | EVENT_TO_LEVEL | 0x39     // data: player number
};

// The two fields of view of CWorld as the array that Update reads; through the two members the code differs.
struct WorldFieldsOfView {
    char unk_0000[0x1C08];
    F32 fieldsOfView[2];
};
OFFSET_CHECK(CWorld, fieldOfView, 0x1C08);

extern "C" {
extern void* gShadows;                  // manager of the projected ground shadows
extern char lbl_803E0370[];
extern const char* lbl_8039AA7C[4];     // movies that run when nobody touches the main menu
extern F32 lbl_8040506C;                // moves to 0 by 1 per second
extern F32 lbl_80404F6C;                // phase of the field of view under water
extern DatabaseTable* lbl_804057B4;     // paths of the level

int HasAnyInput(InputDevice* device) asm("Controller__HasAnyInput");
int FmvQueue_Update(FmvQueue* movies, S32* done) asm("fn_802387BC");
void UpdateLevelObjects(List<LevelObject>* objects, CCameraMgr* camera) asm("LevelObjectList__UpdateAll");
void UpdateProjectedShadows(void* shadows, CCameraMgr* camera) asm("Render__UpdateObjects");
void UpdateGroundDecals(GroundDecalMgr* decals, CCameraMgr* camera) asm("GroundDecalMgr__Update");
void UpdateSplashes(CSplashMgr* splashes, CCameraMgr* camera) asm("fn_802FC0DC");
PathManager* PathMgr() asm("GetPathMgr");
int AddPathGroup(PathManager* paths, const char* name, unsigned mask, int kind) asm("fn_8026C088");
int LoadPaths(PathManager* paths, DatabaseTable* table) asm("fn_8026C1F0");
int LoadLevelDatabase(LoadContext* context, const char* path, int) asm("fn_801CB330");
int LoadCollision(CCollisionMgr* collision, DatabaseFile* database) asm("fn_8021C004");
void SetDefaultSurface(SurfaceMap* map, const char* name) asm("fn_80248C88");

void fn_80067760(CWorld* self, float dt);
void fn_8006797C(CWorld* self, void* data);
char* fn_80067FA8(CWorld* self, char* path);
void fn_800680E4(CWorld* self, int level, int fade);
void fn_80068360(CWorld* self);
char* CWorld_GetLevelDir(CWorld* self);
void fn_8006AAA8(CWorld* self);
}

static inline void MoveToZero(F32& v, float d) {
    if (v > 0.0f) {
        v -= d;
        if (v < 0.0f) v = 0.0f;
    } else if (v < 0.0f) {
        v += d;
        if (v > 0.0f) v = 0.0f;
    }
}

// One frame; 0 when the level is over.
int CWorld::Update() {
    float dt = gTime.dt;
    if (++frame >= fadeInFrame) {
        fn_80299610(0, 0, 0);
        fadeInFrame = kNoFrame;
    }
    if (showProfiler) Profiler_Print();
    Profiler_Start(PROFILE_GAME_LOGIC);
    fn_8006AAA8(this);
    MoveToZero(lbl_8040506C, gTime.dt);
    fn_80054084();
    if (!fn_8006B484(this)) fn_8006B2F0(this);
    fn_800EDE28();
    if (leaving) fn_80067760(this, 0.1f);
    else fn_80067760(this, dt);
    fn_8006D948(this);
    fn_80088718((char*)environment);
    fn_800554DC((char*)&gGame->hints, gTime.dt);
    fn_80058188(&banner, gTime.dt);
    UiAnimator__UpdateAll((float)gTime.delta * 0.001f);
    fn_8006E140(this, gTime.dt);
    Plant__RefreshParameters();
    fn_801BC2BC(gTime.mode == Clock::kPaused, (float)gTime.delta * 0.001f, gTime.dt);
    if (gWorld->updateActors) CActorMgr_Advance(gActorMgr);
    fn_8003BDDC((char*)gGame->cutscenePlayer);
    if (script && !paused) fn_800995DC((char*)script);
    if (leaving) {
        fn_8029992C(0, 0);
        if (!Fade__IsFadingOut(0)) {
            leaving = 0;
            fn_800680E4(this, -1, -1);
        }
    }
    // The title screen plays a movie after 30 seconds without input.
    if (setup->state == SETUP_TITLE) {
        int input = 0;
        if (gInput->HasDevice(0)) input = HasAnyInput(gInput->GetPlayerDevice(0));
        float seconds = gTime.dt;
        if (!input && !gGame->moviePlaying) gGame->idleTime += seconds;
        else gGame->idleTime = 0.0f;
        if (gGame->idleTime > 30.0f) {
            gGame->moviePlaying = 1;
            StreamQueue__Kill(gSound);
            FmvQueue* movies = (FmvQueue*)FmvQueue__Construct(::operator new(sizeof(FmvQueue)));
            S32 done = 0;
            FmvQueue__AddMovie(movies, lbl_8039AA7C[gGame->nextIdleMovie], 1);
            if (++gGame->nextIdleMovie > 3) gGame->nextIdleMovie = 0;
            fn_802384E8(movies, (void*)fn_8004F378);
            while (!done && FmvQueue_Update(movies, &done)) {}
            fn_802388AC(movies);
            if (movies) FmvQueue__Destroy(movies, 3);
            gGame->moviePlaying = 0;
            const char* track = gLevels[LEVEL_INTRO].music;
            if (strlen(track)) gSound->music.Queue(track, 1, 4.0f, 0.0f);
            gSound->music.cycle = 0;
            gGame->idleTime = 0.0f;
            setup->state = SETUP_TITLE;
        }
    }
    if (!done) {
        if (gWorld->updateCameras) {
            for (unsigned i = 0; i < setup->numViews; i++) {
                fn_80214814(&gCameraMgr[i]);
                if (setup->numPlayers > setup->numViews) fn_80214814(&gCameraMgr[1]);
                orbitCameras[i].yaw += dt * 0.4f;
                char* controls = fn_80053F68(i);
                WaterHit hit;
                Vec3f above = gCameraMgr[i].pos;
                Vec3f eye = above;
                above.y += 1000.0f;
                Segment up(eye, above);
                if (fn_802DD678(gWater, &up, &hit, 0)) {
                    cameraUnderWater = 1;
                    viewLighting[i] = 1;
                } else {
                    cameraUnderWater = 0;
                    viewLighting[i] = 0;
                }
                if (cameraUnderWater) {
                    Clock* clock = &gTime;
                    float phase = lbl_80404F6C + clock->dt * 1.5f;
                    lbl_80404F6C = phase;
                    float amplitude = 2.1f;
                    float slowPhase = phase * 0.33f;
                    float fast = sinf(phase);
                    float slow = sinf(slowPhase);
                    // For the second view this reads previousFieldOfView, as in the original.
                    fn_802B3F2C(slow * amplitude + (fast * amplitude + ((WorldFieldsOfView*)this)->fieldsOfView[i]));
                }
                if (gCameraMgr[i].stack.CurrentId() == kFollowCam && fn_80054618(controls, kActionFollowCameraTest, 0))
                    fn_800F6478(&followCameras[i]);
            }
        }
        CCameraMgr* camera = gCameraMgr;
        fn_802F55DC(gScreenWidth.fov, 1.3333334f, gScreenWidth.nearZ, gScreenWidth.farZ);
        UpdateLevelObjects(&levelObjects, camera);
        UpdateProjectedShadows(gShadows, camera);
        UpdateGroundDecals(gWorldFx40, camera);
        fn_802F3B00(lbl_803E0370);
        if (gWater) fn_802DD3E4(gWater, camera);
        if (gSplashes) UpdateSplashes(gSplashes, camera);
        fn_802EE810(gWorldFx612, camera, 0);
        hud->Draw();
        fn_80066C10(this);
        if (setup->level == LEVEL_D_TMPL) fn_80066D00(this);
        if (leaving) {
            fn_8029992C(0, 0);
            pausePending = 0;
        }
        if (napalm) fn_80082F7C((char*)napalm);
        Profiler_Start(PROFILE_ENGINE_ADVANCE);
        fn_80272438();
        Profiler_Stop(PROFILE_ENGINE_ADVANCE);
        fn_8006B48C(this);
        if (PathMgr()) fn_8026C868(PathMgr());
        fn_802D2420();
        Profiler_Start(PROFILE_RENDER_MANAGER);
        fn_80299188();
        Profiler_Stop(PROFILE_RENDER_MANAGER);
        Profiler_Stop(PROFILE_GAME_LOGIC);
        if (hud->resultsDone) hud->PauseMenu_v120();
    }
    if (done) return 0;
    fn_80278B1C(&lbl_803D617C);
    if (pausePending && !leaving) {
        fn_80068360(this);
        pausePending = 0;
    }
    return 1;
}

extern "C" {
// Ends the level at once.
void fn_800675BC(CWorld* self) {
    fn_80055000(&gGame->persistentData, "bossFightRunning", 0);
    self->done = 1;
}
}

// Restores the volumes; returns the mode the game goes on with.
int CWorld::Exit() {
    int mode;
    if (!backToIntro) mode = CGameMgr::kLevel;
    else {
        Audio__SetMasterSfxVolume(gSound, setup->sfxVolume);
        Audio__SetMasterMusicVolume(gSound, setup->musicVolume);
        Audio__SetMasterDialogVolume(gSound, setup->sfxVolume);
        mode = CGameMgr::kIntroMovies;
    }
    return mode;
}

extern "C" {
// Starts to fade the volumes out, or back to where they were, in so many seconds; ignored while a fade runs.
void fn_80067674(CWorld* self, int out, float time) {
    if (!self->volumeFadeOn) {
        if (out) {
            self->sfxFadeTarget = self->musicFadeTarget = 0.001f;
            self->musicVolume = fn_8025BC04(gSound);
            self->sfxVolume = fn_8025BB94(gSound);
        } else {
            self->musicFadeTarget = self->musicVolume;
            self->sfxFadeTarget = self->sfxVolume;
        }
        if (time <= 0.0f) {
            self->sfxFadeRate = self->sfxVolume;
            self->musicFadeRate = self->musicVolume;
        } else {
            self->sfxFadeRate = self->sfxVolume / time;
            self->musicFadeRate = self->musicVolume / time;
        }
        if (out) {
            self->sfxFadeRate = -self->sfxFadeRate;
            self->musicFadeRate = -self->musicFadeRate;
        }
        self->volumeFadeOn = 1;
    }
}

// One step of the volume fade.
void fn_80067760(CWorld* self, float dt) {
    int sfxDone = 0;
    int musicDone = 0;
    const float zero = 0.0f;
    if (self->volumeFadeOn) {
        float sfx = fn_8025BB94(gSound);
        float music = fn_8025BC04(gSound);
        sfx = self->sfxFadeRate * dt + sfx;
        music = self->musicFadeRate * dt + music;
        if (self->sfxFadeRate <= zero && self->musicFadeRate <= zero) {
            if (sfx <= self->sfxFadeTarget) {
                self->sfxFadeRate = 0.0f;
                sfx = self->sfxFadeTarget;
                sfxDone = 1;
            }
            if (music <= self->musicFadeTarget) {
                music = self->musicFadeTarget;
                self->musicFadeRate = 0.0f;
                musicDone = 1;
            }
        } else {
            if (sfx >= self->sfxFadeTarget) {
                sfx = self->sfxFadeTarget;
                sfxDone = 1;
                self->sfxFadeRate = 0.0f;
            }
            if (music >= self->musicFadeTarget) {
                music = self->musicFadeTarget;
                musicDone = 1;
                self->musicFadeRate = 0.0f;
            }
        }
        Audio__SetMasterSfxVolume(gSound, sfx);
        Audio__SetMasterMusicVolume(gSound, music);
        Audio__SetMasterDialogVolume(gSound, sfx);
        if (musicDone && sfxDone) self->volumeFadeOn = 0;
    }
}
}

void CWorld::HandleEvent(int id, void* data, CActor* sender) {
    switch ((unsigned)id) {
    case EVENT_AVATAR_RESET:
        fn_80066AC8(this, 1);
        break;
    case EVENT_END_WORLD:
        done = 1;
        break;
    case EVENT_FIELD_OF_VIEW:
        fn_8006797C(this, data);
        break;
    case EVENT_RESET_VIEW:
        fn_8028AAE8();
        fn_802F7BEC((char*)&lighting[viewLighting[0]], 1);
        View__Init(&((Scene*)fn_8029ABE0(views[0]))->view);
        unk_1BBC = 15.0f;
        break;
    }
}

extern "C" {
// Gives the field of view to every scene that is drawn on the screen.
void fn_8006797C(CWorld* self, void*) {
    fn_802B3F2C(self->fieldOfView);
    for (Scene* scene = (Scene*)SceneMgr__FindSceneByType(kSceneScreen); scene;
         scene = (Scene*)SceneMgr__FindSceneInListByType(scene, kSceneScreen))
        scene->view.SetFov(self->fieldOfView);
}

// Changes the field of view, in degrees; returns the old one.
float fn_800679F0(CWorld* self, float fov) {
    float old = self->fieldOfView;
    self->fieldOfView = fov;
    self->previousFieldOfView = old;
    CEventDispatcher_Send((char*)&gEvents, EVENT_FIELD_OF_VIEW, 0, 0, 0);
    return self->previousFieldOfView;
}

// Loads the database, collision, surface types and paths of the level. The paths are put into groups by the start of
// their name; the level decides which groups there are. 0 if the level has no data.
int fn_80067A48(CWorld* self) {
    char path[0x100];
    fn_80067FA8(self, path);
    strcat(path, CWorld_GetLevelDir(self));
    if (!LoadLevelDatabase(&gDataPath, path, 0) || !LoadCollision(gCollision, gDataPath.database)) return 0;
    char table[0x100];
    strcpy(table, "tables\\SurfType.tbl");
    fn_80256EBC(gSurfaces, gDataPath.database, table);
    SurfacePairMap__Build(gSurfaceMaterials, gSurfaces);
    SetDefaultSurface(gWorldObj410, "asphalt");
    lbl_804057B4 = (DatabaseTable*)dblFindSection(kChunkPaths, "1000", gDataPath.database, 0);
    fn_8026C008();
    switch (self->setup->level) {
    case LEVEL_DRMTWR:
        AddPathGroup(PathMgr(), "guardian_idle", 0x20, kPathKindCopied);
        AddPathGroup(PathMgr(), "guardian_return", 0x40, kPathKindCopied);
        AddPathGroup(PathMgr(), "shot_curve", 0x80, kPathKindBezier);
        break;
    case LEVEL_ST1RR1:
    case LEVEL_ST1RR2:
    case LEVEL_ST2RR3:
    case LEVEL_D_KUALIFIER:
    case LEVEL_D_KRASHKOURSE:
        AddPathGroup(PathMgr(), "camera", 0x20, kPathKindBezier);
        AddPathGroup(PathMgr(), "target", 0x40, kPathKindBezier);
        AddPathGroup(PathMgr(), "Acamera", 0x80, kPathKindBezier);
        AddPathGroup(PathMgr(), "Atarget", 0x100, kPathKindBezier);
        AddPathGroup(PathMgr(), "Bcamera", 0x200, kPathKindBezier);
        AddPathGroup(PathMgr(), "Btarget", 0x400, kPathKindBezier);
        AddPathGroup(PathMgr(), "Atiki", 0x800, kPathKindBezier);
        AddPathGroup(PathMgr(), "emit_", 0x1000, kPathKindBezier);
        break;
    case LEVEL_D_VINE:
        AddPathGroup(PathMgr(), "treecurve", 0x20, kPathKindBezier);
        break;
    case LEVEL_D_SNOW:
    case LEVEL_D_SANDAIR:
    case LEVEL_D_SNOWTRICK:
        AddPathGroup(PathMgr(), "rail", 0x20, kPathKindBezier);
        AddPathGroup(PathMgr(), "TheRightWay", 0x40, kPathKindBezier);
        break;
    case LEVEL_D_MUMMY:
        AddPathGroup(PathMgr(), "TheRightWay", 0x20, kPathKindBezier);
        AddPathGroup(PathMgr(), "ppath", 0x40, kPathKindBezier);
        break;
    case LEVEL_D_TMPL:
        AddPathGroup(PathMgr(), "path_openshot", 0x20, kPathKindBezier);
        break;
    case LEVEL_HOLONED:
    case LEVEL_HOLOJIM:
    case LEVEL_HOLOBRAD:
    case LEVEL_HOLOPLAY:
        AddPathGroup(PathMgr(), "path", 0x20, kPathKindBezier);
        AddPathGroup(PathMgr(), "AnmlBound", 0x40, kPathKindBezier);
        break;
    case LEVEL_PLNTRM1A:
    case LEVEL_PLNTRM1B:
        AddPathGroup(PathMgr(), "path", 0x20, kPathKindBezier);
        AddPathGroup(PathMgr(), "charge", 0x40, kPathKindBezier);
        break;
    case LEVEL_HOLOJON:
        AddPathGroup(PathMgr(), "path", 0x20, kPathKindBezier);
        AddPathGroup(PathMgr(), "holojon", 0x40, kPathKindBezier);
        break;
    case LEVEL_ST2RAA:
    case LEVEL_ST2RAB:
    case LEVEL_ANMLPZZL:
        AddPathGroup(PathMgr(), "camera", 0x20, kPathKindBezier);
        AddPathGroup(PathMgr(), "target", 0x40, kPathKindBezier);
        AddPathGroup(PathMgr(), "Acamera", 0x80, kPathKindBezier);
        AddPathGroup(PathMgr(), "Atarget", 0x100, kPathKindBezier);
        AddPathGroup(PathMgr(), "Bcamera", 0x200, kPathKindBezier);
        AddPathGroup(PathMgr(), "Btarget", 0x400, kPathKindBezier);
        AddPathGroup(PathMgr(), "squirrel", 0x800, kPathKindBezier);
        AddPathGroup(PathMgr(), "bear", 0x1000, kPathKindBezier);
        AddPathGroup(PathMgr(), "Boulder", 0x2000, kPathKindBezier);
        break;
    }
    AddPathGroup(PathMgr(), "platform", 1, kPathKindBezier);
    AddPathGroup(PathMgr(), "water", 2, kPathKindBezier);
    AddPathGroup(PathMgr(), "GM-", 4, kPathKindBezier);
    AddPathGroup(PathMgr(), "GM_", 8, kPathKindBezier);
    AddPathGroup(PathMgr(), "path", 0x10, kPathKindBezier);
    LoadPaths(PathMgr(), lbl_804057B4);
    fn_80278358(&lbl_803D617C);
    lbl_803D617C.enabled = 0;
    return 1;
}

// Writes the directory of the level, worlds\NAME\, to path.
char* fn_80067FA8(CWorld* self, char* path) {
    strcpy(path, "worlds\\");
    strcat(path, CWorld_GetLevelDir(self));
    strcat(path, "\\");
    return path;
}

// The same as fn_80067FA8.
char* fn_8006800C(CWorld* self, char* path) {
    strcpy(path, "worlds\\");
    strcat(path, CWorld_GetLevelDir(self));
    strcat(path, "\\");
    return path;
}

// Writes the path of a file in the directory of the level.
char* fn_80068070(CWorld* self, char* path, const char* file) {
    strcpy(path, "worlds\\");
    strcat(path, CWorld_GetLevelDir(self));
    strcat(path, "\\");
    strcat(path, file);
    return path;
}

// Leaves for another level (-1: the one already requested) after a fade of the given preset, or at once with -1.
void fn_800680E4(CWorld* self, int level, int fade) {
    if (level != -1) gRequestedLevel[0] = level;
    if (fade == -1) {
        if (!self->backToIntro) self->quit = 1;
        self->done = 1;
    } else {
        if (!Fade__IsFadingOut(0) && !fn_80299838(0)) {
            fn_80299590(fade, 0, 0);
            fn_802602B8(gSound, 1.0f);
        }
        self->leaving = 1;
        fn_80055000(&gGame->persistentData, "last_fade", fade);
        gTime.SetMode(Clock::kPaused);
        self->currentGameSpeed = 0.0f;
        self->gameSpeed = 0.0f;
    }
    for (unsigned i = 0; i < self->setup->numPlayers; i++)
        if (gInput->HasDevice(i)) gInput->GetPlayerDevice(i)->StopRumble(1);
}

// Pauses at the end of the frame, or goes on at once. Neither is done during a fade.
void fn_800682D0(CWorld* self, int on, int showMenu, int stopSound) {
    if (on && fn_80299860(0)) return;
    if (fn_80299838(0)) return;
    self->pauseOn = on;
    self->pauseShowsMenu = showMenu;
    self->pauseStopsSound = stopSound;
    if (on) self->pausePending = 1;
    else fn_80068360(self);
}

// Does what fn_800682D0 asked for.
void fn_80068360(CWorld* self) {
    int on = self->pauseOn;
    int showMenu = self->pauseShowsMenu;
    int stopSound = self->pauseStopsSound;
    if (on) {
        if (!self->hud->messageOpen) {
            if (!self->paused) {
                self->controlWasOff = fn_80066B3C(self) ^ 1;
                self->paused = 1;
            }
            self->hud->unk_6CF10 = showMenu;
            gTime.SetMode(Clock::kPaused);
            self->currentGameSpeed = 0.0f;
            self->gameSpeed = 0.0f;
            if (stopSound) {
                fn_8025B510(gSound, 0);
                fn_802605D0(gSound, gGame->setup.musicVolume * 0.25f);
                fn_80266860((char*)fn_801C0F1C());
            }
            for (unsigned i = 0; i < self->setup->numPlayers;) gInput->GetPlayerDevice(i++)->StopRumble(1);
            fn_80066AC8(self, 0);
            if (showMenu) {
                self->hud->messageOpen = 1;
                self->hud->OpenPauseList();
                self->hud->unk_6CF38.anims->StopAll();
            } else
                self->hud->ClosePauseList();
            self->hud->messageOpen = showMenu;
        } else if (!showMenu)
            self->hud->ClosePauseList();
    } else {
        self->paused = 0;
        self->hud->unk_6CF10 = 0;
        gTime.SetMode(Clock::kNormal);
        self->currentGameSpeed = 1.0f;
        self->gameSpeed = 1.0f;
        if (stopSound) {
            fn_802605D0(gSound, gGame->setup.musicVolume);
            fn_8025B5C0(gSound, 1);
            fn_8026686C((char*)fn_801C0F1C());
        }
        if (!self->controlWasOff) fn_80066AC8(self, 1);
        self->hud->ClosePauseList();
        MenuItemAnimSet* anims = self->hud->unk_6CF38.anims;
        if (anims) anims->StartAll(0);
    }
}

// Stops the game and opens the alchemy cards, or closes them; then the game stays paused.
void fn_8006871C(CWorld* self, int open) {
    if (open) {
        gTime.SetMode(Clock::kPaused);
        self->currentGameSpeed = 0.0f;
        self->gameSpeed = 0.0f;
        unsigned i = 0;
        fn_8025B510(gSound, 0);
        self->hud->messageOpen = 1;
        while (i < self->setup->numPlayers) gInput->GetPlayerDevice(i++)->StopRumble(1);
        fn_80066AC8(self, 0);
        self->hud->unk_6CF38.anims->StopAll();
        self->hud->alchemy.Setup();
        self->hud->alchemy.Open();
    } else
        self->hud->alchemy.Close();
}

// Counts the result of a round (0 or 1), also how often it came in a row.
void fn_800688C0(CWorld* self, int result) {
    if (self->lastResult == result || self->lastResult == 2) self->numSameResults++;
    else {
        self->lastResult = result;
        self->numSameResults = 1;
    }
    self->numResults[result]++;
}

// Name of the directory of the level.
char* CWorld_GetLevelDir(CWorld* self) {
    return (char*)gLevels[self->setup->level].name;
}
}

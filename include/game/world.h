#ifndef GAME_WORLD_H
#define GAME_WORLD_H
// The application of the game and the running level.
#include "port/types.h"
#include "math/vec.h"
#include "game/actor.h"
#include "game/array.h"
#include "game/camera.h"
#include "game/check.h"
#include "game/collision.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/game_mgr.h"
#include "game/level.h"
#include "game/light.h"
#include "game/menu.h"
#include "game/model.h"
#include "game/query.h"
#include "game/save.h"
#include "game/surface_map.h"
#include "game/surface_pairs.h"
#include "game/surface_types.h"
#include "game/text.h"
#include "game/weapons.h"

class CAvatar;
class CGameMgr;
class NapalmManager;
class LevelScript;
class CSimple;
class Sfx3DPlayer;
struct SplashSpawner;
struct GroundShadowModel;

// Banner that scrolls in at the bottom of the screen and out again (descriptive name).
struct ScrollingBanner {
    S32 active;
    F32 showTime;                 // 0x04, game time at which it starts to scroll in
    F32 hideTime;                 // 0x08, and out
    F32 y;                        // 0x0C, distance from the bottom
    F32 height;                   // 0x10
    GP(TextItem) text;            // 0x14

    ScrollingBanner();            // 0x80057EF0
    ~ScrollingBanner();           // 0x80057F20
};
SIZE_CHECK(ScrollingBanner, 0x18);

// An actor of the level file and its settings there. An actor reads them in four passes: when it is created, for its AI script,
// when that starts, and when all others exist.
struct EnvironmentActor {
    enum { kNumPasses = 4 };

    GP(CSimple) actor;
    GP(char) settings[kNumPasses];    // 0x04, what each pass read, in the level file
    S32 settingsSize[kNumPasses];     // 0x14, bytes
};
SIZE_CHECK(EnvironmentActor, 0x24);

// The actors of the level file (name from the recovered functions).
struct Environment {
    GP(Array<EnvironmentActor>) actors;
    S32 loaded;                   // 0x04, the settings are in memory, only while the level loads

    Environment();                // 0x800879A0
    ~Environment();               // 0x800879AC
};
SIZE_CHECK(Environment, 0x8);

// Bits of CWorld::duckFlags: a volume goes down, waits for the end of the voice-over, and comes back.
enum DuckFlag {
    DUCK_MUSIC_DOWN = 0x1,
    DUCK_MUSIC_WAIT = 0x2,
    DUCK_MUSIC_UP = 0x4,
    DUCK_SFX_DOWN = 0x8,
    DUCK_SFX_WAIT = 0x10,
    DUCK_SFX_UP = 0x20
};

// Index in CWorld::updating.
enum WorldPart {
    kWorldActors = 0,
    kWorldCameras = 1
};

// Objects that are drawn each frame (LevelObjectList__Add and so on). It does not own them.
struct LevelObjectList : List<LevelObject> {
    LevelObjectList();
    ~LevelObjectList();
};

// A running level with its players, cameras, menus and managers (name from the recovered functions). gWorld points to it.
class CWorld : public AppState, public EventHandler {
public:
    enum { kMaxPlayers = 2 };

    WeaponRegistry weapons;                   // 0x0020
    S32 done;                                 // 0x0028, Update returns 0
    GP(NapalmManager) napalm;                 // 0x002C, only in two test levels
    S32 unk_0030;
    S32 paused;                               // 0x0034
    S32 controlWasOff;                        // 0x0038, player control was off when the pause began
    S32 playerControl;                        // 0x003C
    S32 leaving;                              // 0x0040, a level change waits for the fade
    S32 lastResult;                           // 0x0044, 2 for none; it stays 2, see CWorld__CountResult
    S32 numResults[2];                        // 0x0048, wins of each player in a Dinky game
    S32 numSameResults;                       // 0x0050, shown as games won in a row, but counts all
    Vec3f startPos[kMaxPlayers];              // 0x0054, setting startPos%d
    F32 startRot[kMaxPlayers];                // 0x006C, setting startRot%d
    Vec3f unk_0074[kMaxPlayers][20];          // the next three are set to 0, never read
    F32 unk_0254[kMaxPlayers][20];
    S32 unk_02F4[kMaxPlayers][20];
    S32 updating[2];                          // 0x0394, by WorldPart: 0 makes that part stand still
    GP(CGameMgr) game;                        // 0x039C
    GP(GameSetup) setup;                      // 0x03A0
    S32 pausePending;                         // 0x03A4, the next three are for CWorld__ApplyPause
    S32 pauseOn;                              // 0x03A8
    S32 pauseShowsMenu;                       // 0x03AC
    S32 pauseStopsSound;                      // 0x03B0
    S32 volumeFadeOn;                         // 0x03B4
    F32 musicFadeRate;                        // 0x03B8
    F32 sfxFadeRate;                          // 0x03BC
    F32 sfxVolume;                            // 0x03C0
    F32 musicVolume;                          // 0x03C4
    F32 sfxFadeTarget;                        // 0x03C8
    F32 musicFadeTarget;                      // 0x03CC
    S32 views[kMaxPlayers];                   // 0x03D0, scene handles
    S32 numViews;                             // 0x03D8
    GP(CAvatar) players[kMaxPlayers];         // 0x03DC
    U32 numPlayers;                           // 0x03E4
    S32 unk_03E8[2];                          // 3, never read
    GP(ModelRef) playerModels[2];             // 0x03F0
    U32 numPlayerModels;                      // 0x03F8
    F32 gameSpeed;                            // 0x03FC, requested speed of gTime
    F32 smoothing;                            // 0x0400, requested weight for Clock::SetSmoothing
    F32 currentGameSpeed;                     // 0x0404
    F32 currentSmoothing;                     // 0x0408
    U32 frame;                                // 0x040C
    SurfaceMap surfaceMap;                    // 0x0410
    U32 debugBoxTest;                         // 0x052C, 1 to 4: marks the objects in a box before the camera
    S32 debugRayTest;                         // 0x0530, prints what the camera looks at
    CCollisionMgr collision;                  // 0x0534
    CSurfaceTable surfaces;                   // 0x1638
    SurfacePairMap surfaceMaterials;          // 0x164C
    List<LevelObject> unk_1674;               // empty; the type of its elements is not known
    WorldLighting lighting[2];                // 0x1684, settings light and light2
    S32 viewLighting[2];                      // 0x1AD4, index in lighting for each view
    S32 currentLighting;                      // 0x1ADC
    LensFlare lensFlare;                      // 0x1AE0
    LightGlowSet lightGlows;                  // 0x1B58
    LevelObjectList levelObjects;             // 0x1BAC
    F32 unk_1BBC;                             // 15 after EVENT_RESET_VIEW, never read
    F32 effectEdgeSpeed;                      // 0x1BC0, the next seven are for CWorld__ApplyScreenTint; per second
    F32 effectRadiusSpeed;                    // 0x1BC4
    F32 effectEdge;                           // 0x1BC8, width of the edge
    F32 effectRadius;                         // 0x1BCC, half the size of the middle
    F32 effectTimeLeft;                       // 0x1BD0
    U32 effectColor1;                         // 0x1BD4, of the whole screen
    U32 effectColor2;                         // 0x1BD8, of the middle
    char unk_1BDC[0xC];
    GP(GroundShadowModel) shadowModel;        // 0x1BE8
    GP(GroundShadowModel) squareShadowModel;  // 0x1BEC, not used
    ScrollingBanner banner;                   // 0x1BF0
    F32 fieldOfView[2];                       // 0x1C08, the current one (tunable FieldOfView of Display) and the one before
    CCameraMgr cameraMgrs[kMaxPlayers];       // 0x1C10, gCameraMgr points to the first
    TakFreeCamera freeCameras[kMaxPlayers];   // 0x1DD0
    TakTetherCamera tetherCameras[kMaxPlayers];           // 0x25F0
    OrbitCamera orbitCameras[kMaxPlayers];                // 0x26A8
    TakBanjoCamera banjoCameras[kMaxPlayers];             // 0x2718
    TakFirstPersonCamera firstPersonCameras[kMaxPlayers]; // 0x2A48
    FixedCamera fixedCameras[kMaxPlayers];                // 0x2AC0
    GeneralCamera generalCameras[kMaxPlayers];            // 0x2B08
    LinkCamera linkCameras[kMaxPlayers];                  // 0x2B90
    AttachedCamera attachedCameras[kMaxPlayers];          // 0x2C50
    SpectatorCamera spectatorCameras[kMaxPlayers];        // 0x2CD8
    FollowCamera followCameras[kMaxPlayers];              // 0x2D18
    PathCamera pathCameras[kMaxPlayers];                  // 0x31D8
    SidePathCamera sidePathCameras[kMaxPlayers];          // 0x3260
    UserCamera userCameras[kMaxPlayers];                  // 0x32D0
    BoardCamera boardCameras[kMaxPlayers];                // 0x3528
    FlexibleCamera flexibleCameras[kMaxPlayers];          // 0x3600
    StickCamera stickCameras[kMaxPlayers];                // 0x3768
    CameraLOD actorLod;                       // 0x3818, settings ActorLOD
    S32 cameraMode;                           // 0x3868
    S32 startsUnderWater;                     // 0x386C, first value of cameraUnderWater, always 0
    S32 cameraUnderWater;                     // 0x3870
    S32 unk_3874;                             // 0, never read; so are unk_3898, unk_38B4, unk_38C8 and unk_3900
    GP(MainMenu) mainMenu;                    // 0x3878, only in the main menu level
    GP(LoadGameMenu) loadMenu;                // 0x387C
    GP(SaveGameMenu) saveMenu;                // 0x3880
    S32 autosaving;                           // 0x3884, the save menu saves without a list of games; nothing sets it to 1
    S32 isNewAdventure;                       // 0x3888, the memory card menus offer to go on without a save
    GP(PauseMenu) hud;                        // 0x388C, the menus and displays of a running level
    char unk_3890[8];
    S32 unk_3898;
    F32 unk_389C[2];                          // 0.5, never read
    GP(Sfx3DPlayer) plantSounds;              // 0x38A4
    char unk_38A8[4];
    S32 quit;                                 // 0x38AC, set when the level ends for good, never read
    S32 backToIntro;                          // 0x38B0, Exit returns kIntroMovies instead of kLevel; nothing sets it to 1
    S32 unk_38B4;
    S32 unk_38B8;                             // 2, never read
    S32 showProfiler;                         // 0x38BC
    S32 logEvents;                            // 0x38C0, print the events that scripts send
    S32 showHeap;                             // 0x38C4, line of the debug overlay
    S32 unk_38C8;
    F32 unk_38CC;                             // 0.7, never read
    char unk_38D0[8];
    S32 voiceOverYields;                      // 0x38D8, the last voice-over had kVoiceOverYields: one without that flag stops it
    S32 inputDisabled;                        // 0x38DC, Camera__DisableUserInputMaster
    S32 surfaceHot;                           // 0x38E0, numbers of the surface types with these names
    S32 surfaceLava;                          // 0x38E4
    S32 surfaceSlow;                          // 0x38E8
    S32 surfaceIceSlide;                      // 0x38EC
    S32 surfaceMud;                           // 0x38F0
    GP(LevelScript) script;                   // 0x38F4
    GP(Environment) environment;              // 0x38F8
    GP(SplashSpawner) splashes;               // 0x38FC, makes the splashes of the scripts and pickups
    S32 unk_3900;
    U32 duckFlags;                            // 0x3904, DuckFlag
    F32 duckMusic;                            // 0x3908, volume during the voice-over, part of the normal one
    F32 duckSfx;                              // 0x390C
    U32 fadeInFrame;                          // 0x3910, frame that starts the fade in, 0x7FFFFFFF for none

    CWorld(CGameMgr* game, GameSetup* setup);                     // 0x80064770
    virtual ~CWorld();                                            // slot 0, 0x80064F30
    virtual int Init();                                           // slot 1, 0x80065ABC
    virtual int Update();                                         // slot 2, 0x80066D60
    virtual int Exit();                                           // slot 3, 0x80067604
    virtual OrbitCamera* GetOrbitCamera(int player);              // slot 4, 0x80182564
    virtual int GetSaveSize();                                    // slot 5, 0x80070948
    virtual void SaveState(char* data, int save);                 // slot 6, 0x800709A4, reads the data back when save is 0
    virtual void HandleEvent(int id, void* data, CActor* sender); // slot 1 of EventHandler, 0x800678A4

    CAvatar* GetPlayer(unsigned int i) { return i < numPlayers ? players[i] : 0; }
    int GetLevel() { return setup->level; }
};
SIZE_CHECK(CWorld, 0x3914);
OFFSET_CHECK(CWorld, startPos, 0x54);
OFFSET_CHECK(CWorld, setup, 0x3A0);
OFFSET_CHECK(CWorld, players, 0x3DC);
OFFSET_CHECK(CWorld, surfaceMap, 0x410);
OFFSET_CHECK(CWorld, collision, 0x534);
OFFSET_CHECK(CWorld, surfaces, 0x1638);
OFFSET_CHECK(CWorld, lighting, 0x1684);
OFFSET_CHECK(CWorld, lensFlare, 0x1AE0);
OFFSET_CHECK(CWorld, levelObjects, 0x1BAC);
OFFSET_CHECK(CWorld, banner, 0x1BF0);
OFFSET_CHECK(CWorld, cameraMgrs, 0x1C10);
OFFSET_CHECK(CWorld, followCameras, 0x2D18);
OFFSET_CHECK(CWorld, stickCameras, 0x3768);
OFFSET_CHECK(CWorld, mainMenu, 0x3878);
OFFSET_CHECK(CWorld, hud, 0x388C);
OFFSET_CHECK(CWorld, plantSounds, 0x38A4);
OFFSET_CHECK(CWorld, surfaceHot, 0x38E0);
OFFSET_CHECK(CWorld, fadeInFrame, 0x3910);
#ifdef UNIT_COPIES       // see game/unit.h
inline OrbitCamera* CWorld::GetOrbitCamera(int player) { return &orbitCameras[player]; }
#endif

extern "C" {
extern GP(CWorld) gWorld;
extern GP(CWorld) gWorldAlias;        // the same pointer
extern GP(CameraLOD) gActorLod;   // &gWorld->actorLod
}

#endif

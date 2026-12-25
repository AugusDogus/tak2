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
#include "game/level.h"
#include "game/light.h"
#include "game/menu.h"
#include "game/model.h"
#include "game/query.h"
#include "game/save.h"
#include "game/text.h"
#include "game/weapons.h"

class CAvatar;
class CGameMgr;
class NapalmManager;
class CSimple;
class Sfx3DPlayer;
struct SplashSpawner;

// Surface types of the level geometry by part number (name from the recovered functions). gWorldObj410 points to it.
class SurfaceMap : public ActorInterface {
public:
    S32 defaultSurface;           // 0x04, for parts that are not in the table
    S32 newestPart;               // 0x08, part number of the surface that was added last
    S32 currentPart;              // 0x0C, for a part number below 0
    S32 last;                     // 0x10, the table is a ring that holds the parts first to last
    S32 first;                    // 0x14
    S32 ordered;                  // 0x18, 0 while the part numbers run over: then last is below first
    S32 table[64];                // 0x1C

    SurfaceMap();                                                                   // 0x802577A0
    virtual ~SurfaceMap();                                                          // slot 4, 0x80259DC8
    virtual Vec3f ActorInterface_v06(const Vec3f& point);                           // slot 6, 0x80259DFC
    virtual Vec3f ActorInterface_v07(const Vec3f& point);                           // slot 7, 0x80259E1C
    virtual Vec3f ActorInterface_v08(const Vec3f& point);                           // slot 8, 0x80259E3C, zero
    virtual Vec3f ActorInterface_v09(const Vec3f& dir);                             // slot 9, 0x80259E7C
    virtual Vec3f ActorInterface_v10(const Vec3f& dir);                             // slot 10, 0x80259E9C
    virtual int ActorInterface_v11(const Vec3f& point, const Vec3f& dir, int part); // slot 11, 0x80259ECC
    virtual int ActorInterface_v12();                                               // slot 12, 0x80259EBC
    virtual void ActorInterface_v13(int value);                                     // slot 13, 0x80259EC4
};
SIZE_CHECK(SurfaceMap, 0x11C);
OFFSET_CHECK(SurfaceMap, table, 0x1C);

// Banner that scrolls in at the bottom of the screen and out again (descriptive name).
struct ScrollingBanner {
    S32 active;
    F32 showTime;                 // 0x04, game time at which it starts to scroll in
    F32 hideTime;                 // 0x08, and out
    F32 y;                        // 0x0C, distance from the bottom
    F32 height;                   // 0x10
    GP(TextItem) text;            // 0x14

    ScrollingBanner();            // 0x80057EF0, the destructor is ScrollingBanner__dtor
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
    S32 lastResult;                           // 0x0044, counted by CWorld__CountResult; 2 for none
    S32 numResults[2];                        // 0x0048
    S32 numSameResults;                       // 0x0050
    Vec3f startPos[kMaxPlayers];              // 0x0054, setting startPos%d
    F32 startRot[kMaxPlayers];                // 0x006C, setting startRot%d
    Vec3f unk_0074[kMaxPlayers][20];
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
    S32 unk_03E8[2];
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
    List<LevelObject> levelObjects;           // 0x1BAC
    F32 unk_1BBC;
    F32 effectSpeedX;                         // 0x1BC0, the next seven are for CWorld__ApplyScreenTint; per second
    F32 effectSpeedY;                         // 0x1BC4
    F32 effectX;                              // 0x1BC8, width of the edge
    F32 effectY;                              // 0x1BCC, radius of the middle
    F32 effectTimeLeft;                       // 0x1BD0
    U32 effectColor1;                         // 0x1BD4, of the whole screen
    U32 effectColor2;                         // 0x1BD8, of the middle
    char unk_1BDC[0xC];
    S32 shadowTexture;                        // 0x1BE8
    S32 squareShadowTexture;                  // 0x1BEC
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
    S32 unk_386C;
    S32 cameraUnderWater;                     // 0x3870
    S32 unk_3874;
    GP(MainMenu) mainMenu;                    // 0x3878, only in the main menu level
    GP(LoadGameMenu) loadMenu;                // 0x387C
    GP(SaveGameMenu) saveMenu;                // 0x3880
    S32 autosaving;                           // 0x3884, the save menu saves without a list of games; nothing sets it to 1
    S32 inGame;                               // 0x3888, the memory card menus offer to go on without a save
    GP(PauseMenu) hud;                        // 0x388C, the menus and displays of a running level
    char unk_3890[8];
    S32 unk_3898;
    F32 unk_389C[2];
    GP(Sfx3DPlayer) plantSounds;              // 0x38A4
    char unk_38A8[4];
    S32 quit;                                 // 0x38AC, set when the level ends for good, never read
    S32 backToIntro;                          // 0x38B0, Exit returns kIntroMovies instead of kLevel
    S32 unk_38B4;
    S32 unk_38B8;
    S32 showProfiler;                         // 0x38BC
    S32 logEvents;                            // 0x38C0, print the events that scripts send
    S32 showHeap;                             // 0x38C4, line of the debug overlay
    S32 unk_38C8;
    F32 unk_38CC;
    char unk_38D0[8];
    S32 voiceOverLocked;                      // 0x38D8, the voice-over that runs has VOICE_YIELDS: one without that flag stops it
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

// The logos and the copyright text before the main menu (descriptive name).
class TitleState : public AppState {
public:
    GP(CGameMgr) game;                // 0x004
    GP(GameSetup) setup;              // 0x008
    GP(void) sprites;                 // 0x00C, texture set
    S32 unk_010;
    U8 clearColor[4];                 // 0x014
    TextItem text;                    // 0x018, copyright
    MenuItem background;              // 0x204
    MenuItem unk_3A0;
    MenuItem unk_53C[3];
    MenuItem unk_A10;
    MenuItem unk_BAC;
    MenuItem unk_D48;
    S32 step;                         // 0xEE4
    F32 timeLeft;                     // 0xEE8, of the copyright text
    S32 unk_EEC;

    TitleState(CGameMgr* game, GameSetup* setup);     // 0x8003C2E8
    virtual ~TitleState();                            // slot 0, 0x8003C384
    virtual int Init();                               // slot 1, 0x8003C460
    virtual int Update();                             // slot 2, 0x8003C968
    virtual int Exit();                               // slot 3, 0x8003CA38
};
SIZE_CHECK(TitleState, 0xEF0);
OFFSET_CHECK(TitleState, step, 0xEE4);

// The memory card check when the game starts (descriptive name).
class CardCheckState : public AppState {
public:
    GP(CGameMgr) game;                // 0x00004
    GP(GameSetup) setup;              // 0x00008
    MemoryCardBootCheck menu;         // 0x0000C
    U8 clearColor[4];                 // 0x46A00
    S32 unk_46A04;

    CardCheckState(CGameMgr* game, GameSetup* setup); // 0x8003CA9C
    virtual ~CardCheckState();                        // slot 0, 0x8003CB08
    virtual int Init();                               // slot 1, 0x8003CB88
    virtual int Update();                             // slot 2, 0x8003CC08
    virtual int Exit();                               // slot 3, 0x8003CCE8
};
SIZE_CHECK(CardCheckState, 0x46A08);
OFFSET_CHECK(CardCheckState, clearColor, 0x46A00);

// The loading screen; its state is in globals (descriptive name). Part of CGameMgr.
struct LoadingScreen {
    LoadingScreen();                  // 0x800557E0
    ~LoadingScreen();                 // 0x80055840
};
SIZE_CHECK(LoadingScreen, 1);

// CGameMgr::characters. The names are those of the models (lbl_8039A314).
enum PlayerCharacter {
    CHARACTER_DAVE = 0,               // Tak
    CHARACTER_DAVE2 = 1,
    CHARACTER_JB = 2,
    CHARACTER_LOK = 3,
    CHARACTER_JIBOLBA = 4,
    CHARACTER_FLORA = 5,
    CHARACTER_FAUNA = 6,
    CHARACTER_DEADJUJU = 7,
    CHARACTER_TLALOC = 8
};

// CGameMgr::guise, the spirit animal that Tak can call or has become. The attack costs in AvatarTuning have the names of the animals.
enum SpiritAnimal {
    SPIRIT_NONE = 0,
    SPIRIT_JAGUAR = 1,                // model TakCat
    SPIRIT_DRAGON = 2,
    SPIRIT_PIRANHA = 4,
    SPIRIT_EAGLE = 8
};

// The game, the static object gGameMgrStatic (name from the recovered functions). gGame points to it.
class CGameMgr : public GameApp {
public:
    // Argument of SetMode.
    enum Mode { kTitle = 1, kCardCheck = 2, kLevel = 3, kIntroMovies = 4 };

    S32 menuScreen;                   // 0x00AC, screen of the main menu, 0 for the first
    S32 dinkyLevel;                   // 0x00B0, mini game chosen in the Dinky Temple, LevelId
    S32 unlockExtras;                 // 0x00B4, cheats
    S32 unlockDinkyGames;             // 0x00B8
    S32 unlockCharacters;             // 0x00BC
    S32 menuDevice;                   // 0x00C0, input device that has the menu, -1 for any
    S32 templeEnterWay;               // 0x00C4, DinkyTemple__SetTempleEnterWay
    S32 choosingPlayers;              // 0x00C8, a Dinky game was chosen in the main menu: screen 1 asks for one or two players
    S32 gameOverShown;                // 0x00CC, the message at the end of a Dinky game is open; never read
    char unk_00D0[0xC];
    GP(DinkyTemple) dinkyTemple;      // 0x00DC
    S32 cardUsable;                   // 0x00E0, the memory card could be mounted; never read
    F32 idleTime;                     // 0x00E4, seconds without input in the main menu
    S32 moviePlaying;                 // 0x00E8
    S32 optionsFromMainMenu;          // 0x00EC, the options menu returns to the main menu, not to the pause menu
    S32 twoPlayers;                   // 0x00F0
    S32 characters[2];                // 0x00F4, PlayerCharacter of each player
    S32 nextIdleMovie;                // 0x00FC, 0 to 3
    S32 unk_0100;
    S32 unk_0104;                     // 1 at the start, switched by a combination of buttons in the pause menu; never read
    S32 unk_0108;
    S32 unk_010C;
    GP(AppState) currentState;        // 0x0110
    GameSetup setup;                  // 0x0114
    S32 permanentDataLoaded;          // 0x0150, never read
    S32 unk_0154;
    S32 unk_0158;
    PersistentData persistentData;    // 0x015C
    HintTable hints;                  // 0x516C
    LoadingScreen loadingScreen;      // 0x549C
    GP(CutscenePlayer) cutscenePlayer; // 0x54A0
    GP(SaveGame) saveGame;            // 0x54A4
    S32 startPhase;                   // 0x54A8, value of "phase" in a new game
    S32 unk_54AC;
    S32 unk_54B0;
    GP(void) guiseData;               // 0x54B4, database with the model of the guise
    S32 guise;                        // 0x54B8, SpiritAnimal, -1 before the first level

    CGameMgr();                                       // 0x80052B88
    virtual ~CGameMgr();                              // slot 0, 0x80052D04
    virtual void Configure(EngineConfig* config);     // slot 1, 0x80052DA4
    virtual int GameApp_v02();                        // slot 2, 0x80181DF0
    virtual void GameApp_v03(int value);              // slot 3, 0x80181DF8
    virtual int Init();                               // slot 4, 0x80052EAC
    virtual int Shutdown();                           // slot 6, 0x80053344
    virtual void SetMode(int mode);                   // slot 7, 0x80053388

    // Whether a level runs with two players.
    int IsTwoPlayerLevel(int level) const {
        int two = 0;
        unsigned flags = gLevels[level].flags;
        if ((flags & LEVEL_TWO_PLAYERS) || (twoPlayers && (flags & LEVEL_ONE_OR_TWO_PLAYERS))) two = 1;
        return two;
    }
};
SIZE_CHECK(CGameMgr, 0x54BC);
OFFSET_CHECK(CGameMgr, menuScreen, 0xAC);
OFFSET_CHECK(CGameMgr, dinkyTemple, 0xDC);
OFFSET_CHECK(CGameMgr, setup, 0x114);
OFFSET_CHECK(CGameMgr, persistentData, 0x15C);
OFFSET_CHECK(CGameMgr, hints, 0x516C);
OFFSET_CHECK(CGameMgr, cutscenePlayer, 0x54A0);
OFFSET_CHECK(CGameMgr, guise, 0x54B8);

extern "C" {
extern GP(CWorld) gWorld;
extern GP(CWorld) gWorldAlias;        // the same pointer
extern CGameMgr gGameMgrStatic;
extern GP(CGameMgr) gGame;
extern GP(SurfaceMap) gWorldObj410;   // &gWorld->surfaceMap
extern GP(CameraLOD) gWorldObj3818;   // &gWorld->actorLod
extern S32 lbl_80404EE4;              // either of these two skips the title screen
extern S32 lbl_80404EE8;
extern S32 lbl_80404F00;              // the loading screen is up
extern const char* lbl_8039A314[];    // names of the player models, by PlayerCharacter
}

#endif

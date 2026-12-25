#ifndef GAME_LEVEL_H
#define GAME_LEVEL_H
// The level table, the settings of a game, the level script, hints, cutscenes and the Dinky Temple.
#include "port/types.h"
#include "math/vec.h"
#include "game/check.h"
#include "game/events.h"
#include "game/script.h"

struct MenuItem;
struct CutsceneCommand;

// Level ids, the rows of gLevels. The names are the original directory or movie names of the levels.
enum LevelId {
    LEVEL_ST1N1 = 0,              // Tak's Dream
    LEVEL_ST1D1 = 1,              // Wetstone Lake
    LEVEL_ST1RR1 = 2,             // Bedlam Falls
    LEVEL_ST1N2 = 3,              // Dream's Return
    LEVEL_ST1D2 = 4,              // Greenheart Forest
    LEVEL_ST1N3 = 5,              // Tower Approach
    LEVEL_ST1D3 = 6,              // Gloomleaf Swamp
    LEVEL_ARENA = 7,              // Woody Arena
    LEVEL_ST1RR2 = 8,             // Silverfin River
    LEVEL_ST1N4 = 9,              // Pandemonium Gates
    LEVEL_PLNTRM1A = 10,          // Skyrock Crater
    LEVEL_PLNTRM1B = 11,          // Planetarium
    LEVEL_DRMTWR = 12,            // The Dream Guardian
    LEVEL_ST2MJINT = 13,          // Moon Juju Interlude
    LEVEL_ANMLTMPL = 14,          // Pachyderm Shrine
    LEVEL_ST2RAA = 15,            // Gyre Mountain
    LEVEL_ST2RWA = 16,            // Pachyderm Rift
    LEVEL_ST2RAB = 17,            // Hotfoot Springs
    LEVEL_ST2RWB = 18,            // Gyre Mountain Rift
    LEVEL_ST2RWC = 19,            // Hotfoot Rift
    LEVEL_ANMLPZZL = 20,          // The Wanderlands
    LEVEL_ST2RR3 = 21,            // Rift River
    LEVEL_DRMFORT = 22,           // Dream Fortress
    LEVEL_FINAL = 23,             // Tlaloc's Sanctuary
    LEVEL_D_PHNX = 24,            // Phoenix Fight
    LEVEL_D_SNOW = 25,            // Snowboard Race
    LEVEL_D_SANDAIR = 26,         // Sandboard Trick Score
    LEVEL_D_SNOWTRICK = 27,       // Snowboard Air Time
    LEVEL_D_VINE = 28,            // Vine Climb
    LEVEL_D_DART = 29,            // Dart Tomb Dodgem
    LEVEL_D_MUMMY = 30,           // Mummy Shuttle
    LEVEL_D_HEAD = 31,            // Balloon Head Showdown
    LEVEL_D_FRENZY = 32,          // Feather Frenzy
    LEVEL_D_SKEE = 33,            // Chuckin' Chickens
    LEVEL_D_FROGGER = 34,         // Frog Derby
    LEVEL_D_TENNIS = 35,          // Chicken Tennis
    LEVEL_D_ARENA = 36,           // Gloomleaf Arena
    LEVEL_D_PULT = 37,            // Catapult Chaos
    LEVEL_D_KUALIFIER = 38,       // Barrel Blitz
    LEVEL_D_KRASHKOURSE = 39,     // Krash Kourse
    LEVEL_D_GLIDE = 40,           // Glide Ride
    LEVEL_D_FLEA = 41,            // Flea Flyer
    LEVEL_D_TMPL = 42,            // Dinky Games
    LEVEL_HOLO = 43,              // Holodeck
    LEVEL_HOLONED = 44,           // Animal test
    LEVEL_HOLODJR = 45,
    LEVEL_HOLOJIM = 46,
    LEVEL_HOLOBRAD = 47,
    LEVEL_HOLOJON = 48,
    LEVEL_HOLOPLAY = 49,          // Play Ground
    LEVEL_HOLOLAING = 50,
    LEVEL_HOLOCHRIS = 51,
    LEVEL_INTRO = 52,             // Main Menu World
    LEVEL_FOREST_ART = 53,
    LEVEL_SWAMP_ART = 54,
    LEVEL_ALPINE_ART = 55,
    LEVEL_PLANETARIUM_ART = 56,
    LEVEL_HIGHLANDSNOW_ART = 57,
    LEVEL_GEOTHERMAL_ART = 58,
    LEVEL_DREAMTEMPLE_ART = 59,
    LEVEL_DREAM_ART = 60,
    LEVEL_VILLAGERIFT_ART = 61,
    LEVEL_MOONJUJUDREAM_ART = 62,
    LEVEL_SHOWCASE = 63,
    LEVEL_TAK2_INTRO = 64,        // Intro Cinematic
    LEVEL_TAK_DEPART = 65,        // Tak Departs Cinematic
    LEVEL_TAK2_END = 66,          // Final Cinematic
    LEVEL_TAK2GCCREDITS = 67,     // CREDITS Cinematic
    LEVEL_WAKE = 68,              // WAKE Cinematic
    LEVEL_GIANT = 69,             // GIANT Cinematic
    LEVEL_PNRIFT2 = 70,           // PNRIFT2 Cinematic
    LEVEL_MNWHILE2 = 71,          // MNWHILE2 Cinematic
    LEVEL_PNRIFT3 = 72            // PNRIFT3 Cinematic
};

// Bits of LevelInfo::flags (descriptive names).
enum LevelFlag {
    LEVEL_IS_MOVIE = 0x8,                 // play the movie of this name, then go on with next
    LEVEL_TWO_PLAYERS = 0x10,             // always two players
    LEVEL_SPLIT_SCREEN = 0x20,            // two views, one above the other
    LEVEL_ONE_OR_TWO_PLAYERS = 0x40,      // two players when CGameMgr::twoPlayers is set
    LEVEL_DINKY_GAME = 0x80,
    LEVEL_NO_ATTACK = 0x100,
    LEVEL_RIVER = 0x200,
    LEVEL_TRACKS = 0x400,                 // feet leave tracks (snow)
    LEVEL_ALWAYS_UNLOCKED = 0x800,        // in the Dinky Temple
    LEVEL_NO_DAMAGE = 0x1000,
    LEVEL_SPLIT_SIDE_BY_SIDE = 0x2000     // two views, side by side
};

// Row of the level table (descriptive name).
struct LevelInfo {
    S32 id;
    GP(const char) name;          // 0x04, directory under worlds, or a movie
    GP(const char) title;         // 0x08, shown to the player
    GP(const char) music;         // 0x0C, stream that starts with the level
    S32 next;                     // 0x10, level id
    S32 unk_14;                   // passed to Gfx__SetClearColorEnabled
    S32 unk_18;
    S32 screenEffect;             // 0x1C, passed to CWorld__SetScreenEffect: 0 none, 2 dream, 5
    U32 flags;                    // 0x20, LevelFlag
    GP(const char) unk_24;        // "snow" or null
    F32 loadTime;                 // 0x28, expected seconds of the loading screen
    S32 avatarLevel;              // 0x2C, above 4 the avatar has more health
    S32 water;                    // 0x30, 0 none, 1 clear, 2 dirty: chooses particles and effects
};
SIZE_CHECK(LevelInfo, 0x34);
OFFSET_CHECK(LevelInfo, flags, 0x20);

// CGameMgr::guise, the animal spirit that the avatar can call or has become.
enum SpiritAnimal {
    SPIRIT_NONE = 0,
    SPIRIT_JAGUAR = 1,
    SPIRIT_DRAGON = 2,
    SPIRIT_PIRANHA = 4,
    SPIRIT_EAGLE = 8
};

// Values of GameSetup::state.
enum GameSetupState {
    SETUP_TITLE = 1,              // main menu level, the title screen waits for START
    SETUP_TITLE_CLOSING = 2,
    SETUP_RETURN_TO_MENU = 4,     // coming back from the Dinky Temple
    SETUP_MAIN_MENU = 5,
    SETUP_LEVEL = 7               // a level or a mini game; only here the game can be paused
};

// Settings of the running game, kept while levels change. Part of CGameMgr, CWorld::setup points to it.
struct GameSetup {
    S32 unk_00;
    S32 level;                    // 0x04, LevelId
    S32 characters[2];            // 0x08
    U32 numPlayers;               // 0x10
    U32 numExtraActors;           // 0x14
    U32 numViews;                 // 0x18
    S32 unk_1C;
    S32 state;                    // 0x20, GameSetupState
    S32 unk_24;
    F32 sfxVolume;                // 0x28
    F32 musicVolume;              // 0x2C
    S32 stereo;                   // 0x30
    S32 rumble[2];                // 0x34
};
SIZE_CHECK(GameSetup, 0x3C);
OFFSET_CHECK(GameSetup, state, 0x20);

// The next level and the choices of the debug menu. gRequestedLevel is the same word as level.
struct LevelRequest {
    S32 unk_00;
    S32 level;                    // 0x04, LevelId, -1 for none
    S32 previous;                 // 0x08
    S32 next;                     // 0x0C
    S32 menuItems[3];             // 0x10
    S32 unk_1C;
    S16 characters[2];            // 0x20
    S32 unk_24;
    S32 restore;                  // 0x28, apply the save record when the level has loaded
};
SIZE_CHECK(LevelRequest, 0x2C);

// Runs the script of a level (from the string "Level script"). Handles the events of EVENT_TO_LEVEL.
class LevelScript : public EventHandler {
public:
    ts_Actor script;              // 0x1C, its thread 1 receives the events, thread 3 runs every frame

    LevelScript(const char* levelPath);                           // 0x800994A0
    virtual ~LevelScript();                                       // slot 0, 0x8009956C
    virtual void HandleEvent(int id, void* data, CActor* sender); // slot 1, 0x8009962C
    virtual int GetSaveSize();                                    // slot 2, 0x8009966C
    virtual void SaveState(char* data, int save);                 // slot 3, 0x800996AC, reads the data back when save is 0
};
SIZE_CHECK(LevelScript, 0x1E8);
OFFSET_CHECK(LevelScript, script, 0x1C);

// Use of a hint (descriptive name).
struct Hint {
    U8 count;                     // times shown
    U8 maxCount;                  // 0x01, 0 for no limit
    char unk_02[2];
    S32 loaded;                   // 0x04, count was read from the persistent data
    F32 delay;                    // 0x08, seconds until it may be shown again
};
SIZE_CHECK(Hint, 0xC);

// The hints that can be on screen (descriptive name). Part of CGameMgr.
struct HintTable {
    enum { kNumHints = 67 };

    Hint hints[kNumHints];
    S32 current;                  // 0x324, 0 for none
    F32 timeLeft;                 // 0x328
    S32 locked;                   // 0x32C, no other hint may replace it

    HintTable();                  // 0x80055420
    ~HintTable();                 // 0x800554B4
};
SIZE_CHECK(HintTable, 0x330);
OFFSET_CHECK(HintTable, current, 0x324);

// Plays the cutscene scripts CutScene\<level>\<name>.cut (descriptive name).
class CutscenePlayer {
public:
    enum { kNumCommands = 5 };

    GP(void) uberFile;            // the script while it loads
    GP(void) text;                // 0x04, the loaded script
    GP(void) textSize;            // 0x08
    S32 unk_0C;                   // not 0 while a script is loaded
    S32 unk_10;
    F32 startTime;                // 0x14
    F32 length;                   // 0x18
    F32 time;                     // 0x1C
    char name[0x20];              // 0x20
    GP(void) databases[3];        // 0x40, released by CutscenePlayer__Unload
    union {                       // 0x4C
        U32 flags;
        struct {
            unsigned high : 20;
            unsigned running : 1; // 0x800
            unsigned low : 11;
        } bits;
    };
    GP(void) bottomBar;           // 0x50, screen quads of the letterbox
    GP(void) topBar;              // 0x54
    S32 unk_58;
    GP(CutsceneCommand) commands; // 0x5C, list
    S32 numCommands;              // 0x60
    S32 unk_64;
    S32 oldCameraMode;            // 0x68
    Vec3f oldCameraPos;           // 0x6C
    F32 oldFov;                   // 0x78
    F32 oldAspect;                // 0x7C
    char movie[0x20];             // 0x80
    U32 unk_A0;
    S32 unk_A4;
    F32 unk_A8;
    Vec3f playerPos;              // 0xAC
    F32 playerYaw;                // 0xB8
    F32 unk_BC[16];
    GP(CutsceneCommand) free[kNumCommands]; // 0xFC, records for commands

    CutscenePlayer();             // 0x8003AB84
    int IsRunning() { return bits.running; }
};
SIZE_CHECK(CutscenePlayer, 0x110);
OFFSET_CHECK(CutscenePlayer, name, 0x20);
OFFSET_CHECK(CutscenePlayer, commands, 0x5C);
OFFSET_CHECK(CutscenePlayer, playerPos, 0xAC);

// State and texts of the Dinky Temple, where the mini games are chosen (name from the script functions).
class DinkyTemple {
public:
    enum { kNumCharacters = 8, kNumLevels = 18 };

    S32 unlocked[kNumCharacters]; // characters
    S32 characters[2];            // 0x20, choice of each player
    S32 levels[kNumLevels];       // 0x28, unlocked mini games, LevelId
    S32 numLevels;                // 0x70
    S32 cursor;                   // 0x74, in levels
    S32 controlsLocked;           // 0x78
    S32 numRounds;                // 0x7C, 3, 5 or 7
    S32 currentRound;             // 0x80
    S32 roundPlay;                // 0x84, 0 for free play
    GP(MenuItem) descriptionText; // 0x88
    S32 numWins[2];               // 0x8C
    S32 lastWinner;               // 0x94, player, 2 for a tie
    GP(MenuItem) lockedTexts[2];  // 0x98, "Player Picked"
    GP(MenuItem) modeTexts[2];    // 0xA0, "Free Play" and "Dinky Challenge"
    GP(MenuItem) unk_A8;          // shown with exitText and nextText
    GP(MenuItem) unk_AC;
    GP(MenuItem) unk_B0;
    GP(MenuItem) exitText;        // 0xB4, "Exit Dinky Temple"
    GP(MenuItem) nextText;        // 0xB8, "Next Option"
    GP(MenuItem) helpText;        // 0xBC, "Help"
    F32 idleTime;                 // 0xC0
    // vtable pointer at 0xC4

    DinkyTemple();                                // 0x8004E568
    virtual ~DinkyTemple();                       // slot 0, 0x8004E57C
    virtual void Reset();                         // slot 1, 0x8004E68C
    virtual void Update();                        // slot 2, 0x8004E920
    virtual void Leave();                         // slot 3, 0x8004F120, back to the main menu
    virtual void StartGame();                     // slot 4, 0x8004F184
    virtual void OnLeft(int device);              // slot 5, 0x8004F1EC, sends event 0x108
    virtual void OnRight(int device);             // slot 6, 0x8004F228, event 0x109
    virtual void OnButtonY(int device);           // slot 7, 0x8004F2A0, event 0x105
    virtual void OnButtonA(int device);           // slot 8, 0x8004F264, event 0x104
    virtual void OnButtonX(int device);           // slot 9, 0x8004F2DC, event 0x144
    virtual void DestroyText();                   // slot 10, 0x8004EE44
    virtual int GetNumLevels();                   // slot 11, 0x8004E738, always 18
    virtual void RefreshUnlocked();               // slot 12, 0x8004E5B0
};
SIZE_CHECK(DinkyTemple, 0xC8);
OFFSET_CHECK(DinkyTemple, levels, 0x28);
OFFSET_CHECK(DinkyTemple, numWins, 0x8C);

extern "C" {
extern LevelInfo gLevels[];               // 73 rows, indexed by LevelId
extern LevelRequest lbl_803C64B4;
extern S32 gRequestedLevel[];             // lbl_803C64B4.level
}

#endif

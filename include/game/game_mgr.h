#ifndef GAME_GAME_MGR_H
#define GAME_GAME_MGR_H
// The game itself, as the engine runs it: what lasts from one level to the next.
#include "port/types.h"
#include "game/check.h"
#include "game/engine.h"
#include "game/save.h"
#include "game/level.h"

// The loading screen; its state is in globals (descriptive name). Part of CGameMgr.
struct LoadingScreen {
    LoadingScreen();                  // 0x800557E0
    ~LoadingScreen();                 // 0x80055840
};
SIZE_CHECK(LoadingScreen, 1);

// CGameMgr::characters. The names are those of the models (gPlayerModelNames).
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
    F32 idleTime;                     // 0x00E4, seconds without input on the title screen
    S32 moviePlaying;                 // 0x00E8, or the load menu is open: idleTime does not grow
    S32 optionsFromMainMenu;          // 0x00EC, the options menu returns to the main menu, not to the pause menu
    S32 twoPlayers;                   // 0x00F0
    S32 characters[2];                // 0x00F4, PlayerCharacter of each player
    S32 nextIdleMovie;                // 0x00FC, 0 to 3
    S32 unk_0100;                     // 0x0100, set to 0, never read; so are unk_010C, unk_0154, unk_54AC and unk_54B0
    S32 pauseCheatFlag;               // 1 at the start, switched by a combination of buttons in the pause menu; never read
    S32 unk_0108;
    S32 unk_010C;
    GP(AppState) currentState;        // 0x0110
    GameSetup setup;                  // 0x0114
    S32 permanentDataLoaded;          // 0x0150, never read
    S32 unk_0154;
    S32 otherStart;                   // 0x0158, always -1; Init does not start the title if it has another value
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
    virtual int GetAppValue();                        // slot 2, 0x80181DF0
    virtual void SetAppValue(int value);              // slot 3, 0x80181DF8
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
extern S32 gGameAppValue;                 // value of SetAppValue, 1 at the start
extern CGameMgr gGameMgrStatic;
extern GP(CGameMgr) gGame;
extern S32 gSkipTitleOnce;              // either of these two skips the title screen
extern S32 gSkipTitle;
extern S32 gLoadingScreenOn;              // the loading screen is up
extern const char* gPlayerModelNames[];    // names of the player models, by PlayerCharacter
}

inline int CGameMgr::GetAppValue() { return gGameAppValue; }
inline void CGameMgr::SetAppValue(int value) { gGameAppValue = value; }

#endif

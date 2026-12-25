// Script natives of the game: levels, avatars, buttons, hints, screen fades, music, random numbers and saving.
#define OWNS_8001B15C
#include "game/functions.h"
#include "math/color.h"
#include "game/avatar.h"
#include "game/engine.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/save.h"
#include "game/script.h"
#include "game/sound.h"
#include "game/world.h"

extern "C" {
extern const char* lbl_80390A54[38];                // texts of the custom hints
void StartFadeOut(int flags, float seconds, Color color, int additive, float, float, int gameTime, int view) asm("fn_80299680");
void ShowHint(HintTable* hints, float seconds, const char* text, int locked) asm("fn_8005574C");

void Game__IsCurrentLevel(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    int level = gWorld->setup->level;
    if (level == CGameMgr_FindLevel(gGame, name)) ts_PushInt(ts, thread, 1);
    else ts_PushInt(ts, thread, 0);
    if (owned && name) delete[] name;
}

void Game__GetAvatar(ts_Actor* ts, int thread) { ts_PushInt(ts, thread, (int)gWorld->GetPlayer(0)); }

void Game__GetThisAvatar(ts_Actor* ts, int thread) { ts_PushInt(ts, thread, (int)PORT_ADDR(ts->actorInfo.actor)); }

void Game__GetAvatarFromPlayerNum(ts_Actor* ts, int thread) { ts_PushInt(ts, thread, (int)gWorld->GetPlayer(ts_PopInt(ts, thread))); }

// When the screen is faded out already, the level that ends does not fade in again.
void Game__SwitchToLevel(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    int level = CGameMgr_FindLevel(gGame, name);
    if (owned) delete name;
    fn_80071A1C(gGame->saveGame, level);
    fn_80067674(fn_80066874(), 1, 0.75f);
    fn_800680E4(fn_80066874(), level, 0);
    if (Fade__IsFadingOut(0) || fn_80299838(0)) gWorld->fadeInFrame = 0x7FFFFFFF;
}

// Arguments: the names of the level and of the shrine.
void Game__WarpToShrine(ts_Actor* ts, int thread) {
    int levelOwned, shrineOwned;
    char* level = ts_PopString(ts, thread, &levelOwned);
    char* shrine = ts_PopString(ts, thread, &shrineOwned);
    CGameMgr* game = gGame;
    fn_80054A80(&game->persistentData, CGameMgr_FindLevel(game, level), (int)shrine, 2);
    if (levelOwned && level) delete[] level;
    if (shrineOwned && shrine) delete[] shrine;
}

// Arguments: the name of the level and the number of the entry point.
void Game__WarpToEntryPoint(ts_Actor* ts, int thread) {
    int owned;
    char* level = ts_PopString(ts, thread, &owned);
    char entry[32];
    sprintf(entry, "EntryPoint%d", ts_PopInt(ts, thread));
    CGameMgr* game = gGame;
    fn_80054B70(&game->persistentData, CGameMgr_FindLevel(game, level), entry);
    if (owned && level) delete[] level;
}

// A mini game in free play ends with a question, with everything else paused. Any other level is left.
void Game__QuitGame() {
    if (gGame->dinkyTemple->roundPlay == 0 && (gLevels[gWorld->setup->level].flags & LEVEL_DINKY_GAME)) {
        gTime.SetMode(Clock::kPaused);
        gWorld->currentGameSpeed = 0.0f;
        gWorld->gameSpeed = 0.0f;
        fn_8025B510(gSound, 0);
        fn_802605D0(gSound, gGame->setup.musicVolume * 0.25f);
        fn_80266860((char*)fn_801C0F1C());
        for (unsigned int i = 0; i < gWorld->setup->numPlayers;) gInput->GetPlayerDevice(i++)->StopRumble(1);
        fn_80066AC8(gWorld, 0);
        gGame->unk_00CC = 1;
        gGame->menuDevice = 0;
        gWorld->hud->OpenMessage("Game Over", "Restart the Game or Quit?", "Restart", "Quit", 0x16B, 0x16C,
                                 (PauseMenu::ResultFunction)fn_8005CBE4, 0, 1);
    } else {
        fn_80070AF0(gWorld);
    }
}

void Game__EndDemo() {}

// Every level is allowed.
void Game__CheckLevelAllowed(ts_Actor* ts, int thread) {
    int owned = 0;
    char* level = ts_PopString(ts, thread, &owned);
    ts_PushInt(ts, thread, 1);
    if (owned && level) delete[] level;
}

// Whether the first player has just pressed A, X, Y or B. Always 0 while the game is paused, like the next two.
void Game__AnyButtonPressed(ts_Actor* ts, int thread) {
    int pressed = 0;
    if (gInput->HasDevice(0)) {
        InputDevice* pad = gInput->GetPlayerDevice(0);
        if (pad->IsPressed(PADKEY_A) || pad->IsPressed(PADKEY_X) || pad->IsPressed(PADKEY_Y) || pad->IsPressed(PADKEY_B)) pressed = 1;
    }
    if (gTime.mode == Clock::kPaused) pressed = 0;
    ts_PushInt(ts, thread, pressed);
}

// Whether the first player has just pressed the action button (input 2 of the avatar).
void Game__ActionButtonPressed(ts_Actor* ts, int thread) {
    int pressed = fn_80119C38((char*)PORT_ADDR(gWorld->GetPlayer(0)->input), 2);
    if (gTime.mode == Clock::kPaused) pressed = 0;
    ts_PushInt(ts, thread, pressed);
}

// Whether a player holds the action button.
void Game__ActionButtonDown(ts_Actor* ts, int thread) {
    int down = fn_80119BE8((char*)PORT_ADDR(gWorld->GetPlayer(ts_PopInt(ts, thread))->input), 2);
    if (gTime.mode == Clock::kPaused) down = 0;
    ts_PushInt(ts, thread, down);
}

void Game__RestoreForReset() {
    fn_8006CBE0(gWorld, 0);
    SaveGame__RestoreForReset(gGame->saveGame);
}

// Resets the avatars and applies the save record that is kept for level 99.
void Game__RestoreOnTaksDeath() {
    fn_8006CBE0(gWorld, 0);
    if (gGame->IsTwoPlayerLevel(gWorld->setup->level)) fn_8006CBE0(gWorld, 1);
    fn_80071874((char*)PORT_ADDR(gGame->saveGame));
}

// Arguments: the number of the text, 1 to show it or 0 to hide it, and the seconds.
void Game__ShowCustomHint(ts_Actor* ts, int thread) {
    int hint = ts_PopInt(ts, thread);
    int show = ts_PopInt(ts, thread) == 1;
    float seconds = ts_PopFloat(ts, thread);
    if (hint) {
        if (show) ShowHint(&gGame->hints, seconds, lbl_80390A54[hint], 1);
        else fn_800557AC((char*)&gGame->hints);
    }
}
}

static inline Color ToColor(const Vec4f& v) {
    Color c;
    c.Set(v);
    return c;
}

extern "C" {
// Arguments: kind of the fade, seconds, red, green, blue, whether the colour is added to the picture, two numbers for the
// kinds that distort the picture, whether it follows the game clock.
void Game__FadeOutLikeThis(ts_Actor* ts, int thread) {
    int kind = ts_PopInt(ts, thread);
    int additive = 1;
    float seconds = ts_PopFloat(ts, thread);
    float red = ts_PopFloat(ts, thread);
    float green = ts_PopFloat(ts, thread);
    float blue = ts_PopFloat(ts, thread);
    if (!ts_PopInt(ts, thread)) additive = 0;
    float distort1 = ts_PopFloat(ts, thread);
    float distort2 = ts_PopFloat(ts, thread);
    int gameTime = ts_PopInt(ts, thread) ? 1 : 0;
    Vec4f color;
    color.x = red;
    color.y = green;
    color.z = blue;
    color.w = 1.0f;
    StartFadeOut(kind, seconds, ToColor(color), additive, distort1, distort2, gameTime, 0);
}

// The same without the colour, which is that of the last fade.
void Game__FadeInLikeThis(ts_Actor* ts, int thread) {
    int kind = ts_PopInt(ts, thread);
    int additive = 1;
    float seconds = ts_PopFloat(ts, thread);
    if (!ts_PopInt(ts, thread)) additive = 0;
    float distort1 = ts_PopFloat(ts, thread);
    float distort2 = ts_PopFloat(ts, thread);
    int gameTime = ts_PopInt(ts, thread) ? 1 : 0;
    fn_802996C4(kind, seconds, additive, distort1, distort2, gameTime, 0);
}

void Game__FadeOut() { fn_80299590(0, 0, 0); }

// Fades in with the preset that the last level change used.
void Game__FadeIn() { fn_80299610(CPersistentData_GetInt((char*)&gGame->persistentData, "last_fade"), 0, 0); }

void Game__IsFading(ts_Actor* ts, int thread) { ts_PushInt(ts, thread, fn_80299860(0)); }

void Game__SetMusicVolume(ts_Actor* ts, int thread) {
    float volume = ts_PopFloat(ts, thread);
    Audio__SetMasterMusicVolume(gSound, volume);
}

void Game__GetMusicVolume(ts_Actor* ts, int thread) { ts_PushFloat(ts, thread, fn_8025BC04(gSound)); }

// Fades the music out in one second and plays the named stream. The name is never freed.
void Game__ChangeMusic(ts_Actor* ts, int thread) {
    int owned = 0;
    char* name = ts_PopString(ts, thread, &owned);
    if (strlen(name)) {
        StreamQueue__ClearPending(gSound);
        fn_802602B8(gSound, 1.0f);
        fn_8025DC20((char*)PORT_ADDR(gSound), name, 1, 0.1f, 0.0f);
    }
}

// Fades the music and the effects. The argument is the time in seconds, also for Game__FadeAudioIn.
void Game__FadeAudioOut(ts_Actor* ts, int thread) {
    float seconds = ts_PopFloat(ts, thread);
    fn_80067674(gWorld, 1, seconds);
}

void Game__FadeAudioIn(ts_Actor* ts, int thread) {
    float seconds = ts_PopFloat(ts, thread);
    fn_80067674(gWorld, 0, seconds);
}

// Arguments: an unused number, the last result, lowest and highest number. Pushes a number that is not the last one, twice.
void Game__GetNewRandomInt(ts_Actor* ts, int thread) {
    ts_PopInt(ts, thread);
    int last = ts_PopInt(ts, thread);
    int lo = ts_PopInt(ts, thread);
    int hi = ts_PopInt(ts, thread);
    ts_PushInt(ts, thread, Game__GetNewRandomIntImpl(&last, lo, hi));
    ts_PushInt(ts, thread, last);
}

// Pushes a number that is not in the list of the last results, and puts it there.
void Game__GetNewRandomIntList(ts_Actor* ts, int thread) {
    int list = ts_PopInt(ts, thread);
    int count = ts_PopInt(ts, thread);
    int lo = ts_PopInt(ts, thread);
    int hi = ts_PopInt(ts, thread);
    ts_PushInt(ts, thread, Game__GetNewRandomIntListImpl(list, count, lo, hi));
}

void SaveGame__BookmarkLevel() { fn_80071960((int)PORT_ADDR(gGame->saveGame)); }

void SaveGame__UseBookmarkForSaves(ts_Actor* ts, int thread) {
    int use = ts_PopInt(ts, thread) != 0;
    if (use) gGame->saveGame->saveLevel = 0;
    else gGame->saveGame->saveLevel = 1;
}

void SaveGame__DisableSaveGame(ts_Actor* ts, int thread) {
    PersistentData* data = &gGame->persistentData;
    fn_80055000(data, "savegameDisabled", ts_PopInt(ts, thread));
}
}

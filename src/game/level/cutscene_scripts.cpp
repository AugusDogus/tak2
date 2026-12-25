// Script natives that start and stop cutscenes.
#include "game/functions.h"
#include "game/level.h"
#include "game/script.h"
#include "game/world.h"

static inline CutscenePlayer* Player() { return gGame->cutscenePlayer; }

extern "C" {
void Cutscene__Play(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    CutscenePlayer__Play(Player(), name, 0, 0, 1);
    if (owned && name) delete[] name;
}

// Arguments: name, whether it may be ended early, number of the player whose camera it uses, whether it has black bars.
void Cutscene__PlayParams(ts_Actor* ts, int thread) {
    int canEnd = 1;
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    if (!ts_PopInt(ts, thread)) canEnd = 0;
    int view = ts_PopInt(ts, thread);
    int bars = ts_PopInt(ts, thread) ? 1 : 0;
    CutscenePlayer__Play(Player(), name, canEnd, view, bars);
    if (owned && name) delete[] name;
}

void Cutscene__IsPlaying(ts_Actor* ts, int thread) { ts_PushInt(ts, thread, Player()->IsRunning()); }

void Cutscene__Abort(ts_Actor* ts, int thread) {
    CutscenePlayer* player = Player();
    if (player->flags & CUTSCENE_RUNNING) CutscenePlayer__Stop(player, 1);
}

void Cutscene__AddBlackCinemaBars(ts_Actor* ts, int thread) { CutscenePlayer__AddBars(Player()); }

void Cutscene__RemoveBlackCinemaBars(ts_Actor* ts, int thread) { CutscenePlayer__RemoveBars(Player()); }

void Cutscene__SetLeaveCamera(ts_Actor* ts, int thread) {
    int leave = ts_PopInt(ts, thread) ? 1 : 0;
    CutscenePlayer* player = Player();
    if (leave) player->flags |= CUTSCENE_LEAVE_CAMERA;
    else player->flags &= ~CUTSCENE_LEAVE_CAMERA;
}

void Cutscene__SetDontSaveCamera(ts_Actor* ts, int thread) { Player()->flags |= CUTSCENE_KEEP_SAVED_CAMERA; }

void Cutscene__RestoreCamera(ts_Actor* ts, int thread) {
    CGameMgr* game = gGame;
    game->cutscenePlayer->flags &= ~CUTSCENE_LEAVE_CAMERA;
    CutscenePlayer__RestoreCamera(game->cutscenePlayer);
}
}

// Script natives that the Dinky games share: progress meters, split screen, timers, scores, laps and messages.
#define OWNS_8001E17C
#include "game/functions.h"
#include "math/geom.h"
#include "math/mtx.h"
#include "game/actor_mgr.h"
#include "game/avatar.h"
#include "game/engine.h"
#include "game/files.h"
#include "game/floater.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/path.h"
#include "game/script.h"
#include "game/world.h"

// Values of CGameMgr::characters, the names are from the table lbl_8039A314.
enum PlayerCharacter {
    CHARACTER_JB = 2,
    CHARACTER_LOK = 3,
    CHARACTER_JIBOLBA = 4,
    CHARACTER_FLORA = 5,
    CHARACTER_FAUNA = 6,
    CHARACTER_DEADJUJU = 7,
    CHARACTER_TLALOC = 8
};

const int kEnemyStateDying = 5;                     // CEnemy::state when the health is used up

// Scales a matrix along its own axes.
static inline void PreScale(Mtx44& mtx, float scale) {
    Mtx44 s;
    s.SetScale(scale, scale, scale);
    mtx.Mul(s, mtx);
}

extern "C" {
extern const U32 lbl_803A150C[3];                   // colours of the two players and of a tie, RGBA

// Pushes the new object, which is the first argument of the functions that update and destroy it. The split screen
// border, the timers, the lap counter and the wrong way message work in the same way.
void DinkyGames__ShowProgressMeters(ts_Actor* ts, int thread) { ts_PushInt(ts, thread, (int)new DinkyProgressMeters); }

void DinkyGames__DestroyProgressMeters(ts_Actor* ts, int thread) {
    DinkyProgressMeters* meters = (DinkyProgressMeters*)ts_PopInt(ts, thread);
    if (meters) delete meters;
}

void DinkyGames__ShowSplitScreenBorder(ts_Actor* ts, int thread) {
    DinkySplitScreenBorder* border = new DinkySplitScreenBorder;
    border->Update();
    ts_PushInt(ts, thread, (int)border);
}

void DinkyGames__UpdateSplitScreenBorder(ts_Actor* ts, int thread) {
    DinkySplitScreenBorder* border = (DinkySplitScreenBorder*)ts_PopInt(ts, thread);
    if (border) border->Update();
}

void DinkyGames__HideSplitScreenBorder(ts_Actor* ts, int thread) {
    DinkySplitScreenBorder* border = (DinkySplitScreenBorder*)ts_PopInt(ts, thread);
    if (border) border->Hide();
}

void DinkyGames__DestroySplitScreenBorder(ts_Actor* ts, int thread) {
    DinkySplitScreenBorder* border = (DinkySplitScreenBorder*)ts_PopInt(ts, thread);
    if (border) delete border;
}

// Arguments: meters, player, path. Shows how far along the path the player is.
void DinkyGames__UpdateProgressMeters(ts_Actor* ts, int thread) {
    DinkyProgressMeters* meters = (DinkyProgressMeters*)ts_PopInt(ts, thread);
    int i = ts_PopInt(ts, thread);
    Path* path = (Path*)ts_PopInt(ts, thread);
    CAvatar* player = gWorld->GetPlayer(i);
    float distance = path->GetNearestDistance(player->pos);
    int index = player->playerIndex;
    float rest = (CPath__GetLength(path) - distance) / CPath__GetLength(path);
    meters->progress[index] = 1.0f - rest;
    meters->Update();
}

// Arguments: meters, player, path, number of laps, distance along the path at the last call, lap. A step from the last
// tenth of the path to the first one completes a lap, a step back takes it away again. Pushes the distance and the lap.
void DinkyGames__UpdateProgressMetersWithLaps(ts_Actor* ts, int thread) {
    DinkyProgressMeters* meters = (DinkyProgressMeters*)ts_PopInt(ts, thread);
    int i = ts_PopInt(ts, thread);
    Path* path = (Path*)ts_PopInt(ts, thread);
    int numLaps = ts_PopInt(ts, thread);
    float previous = ts_PopFloat(ts, thread);
    int oldLap = ts_PopInt(ts, thread);
    CAvatar* player = gWorld->GetPlayer(i);
    float distance = path->GetNearestDistance(player->pos);
    float length = CPath__GetLength(path);
    int lap = oldLap;
    if (previous > length * 0.9f && distance < length * 0.1f) lap++;
    if (previous < length * 0.1f && distance > length * 0.9f) {
        lap = oldLap - 1;
        if (lap < 0) lap = -1;
    }
    if (lap < 0) meters->progress[player->playerIndex] = 0.0f;
    else if (lap >= numLaps) meters->progress[player->playerIndex] = 1.0f;
    else meters->progress[player->playerIndex] = ((float)lap + (1.0f - (length - distance) / length)) / (float)numLaps;
    meters->Update();
    ts_PushFloat(ts, thread, distance);
    ts_PushInt(ts, thread, lap);
}

// Arguments: DinkyGoingWrongWay, player, path. The way is wrong when the player moves within 30 degrees of the direction
// opposite to the path and is not stunned.
void DinkyGames__UpdateGoingWrongWay(ts_Actor* ts, int thread) {
    DinkyGoingWrongWay* message = (DinkyGoingWrongWay*)ts_PopInt(ts, thread);
    int i = ts_PopInt(ts, thread);
    Path* path = (Path*)ts_PopInt(ts, thread);
    CAvatar* player = gWorld->GetPlayer(i);
    float distance = path->GetNearestDistance(player->pos);
    Vec3f point = path->EvaluateAtDistance(distance);
    Vec3f dir = path->GetTangentAtDistance(distance);
    Vec3f* d = &dir;
    Vec3f vel = player->vel;
    Vec3f* v = &vel;
    v->y = 0.0f;
    d->y = 0.0f;
    dir.Normalize();
    vel.Normalize();
    float dot = Dot(dir, vel);
    int wrongWay = 0;
    if (dot < -cosf(Rad(30.0f))) wrongWay = player->stunTime <= 0.0f;
    DinkyGoingWrongWay__SetWrongWay(message, wrongWay, gTime.dt);
}

// Turns the split screen on or off in a level for two players.
void DinkyGames__SplitScreen(ts_Actor* ts, int thread) {
    int split = ts_PopInt(ts, thread);
    if (gGame->IsTwoPlayerLevel(gWorld->setup->level)) {
        if (split) CWorld__SetSplitScreen(gWorld, 1);
        else CWorld__SetSplitScreen(gWorld, 0);
    }
}

void DinkyGames__IsGameOnePlayer(ts_Actor* ts, int thread) {
    int onePlayer = 1;
    if (gGame->IsTwoPlayerLevel(gWorld->setup->level)) onePlayer = 0;
    ts_PushInt(ts, thread, onePlayer);
}

// Counts down from the argument while the game is stopped.
void DinkyGames__ShowCountDownNumberPaused(ts_Actor* ts, int thread) {
    int seconds = ts_PopInt(ts, thread);
    new DinkyCountDown(seconds, 1);
}

void DinkyGames__ShowCountDownNumber(ts_Actor* ts, int thread) {
    int seconds = ts_PopInt(ts, thread);
    new DinkyCountDown(seconds, 0);
}

// The second argument stops the game.
void DinkyGames__ShowStartUpMenu(ts_Actor* ts, int thread) {
    int menu = ts_PopInt(ts, thread);
    int modal = ts_PopInt(ts, thread) != 0;
    new DinkyStartUpMenu(menu, modal);
}

// The last argument of these two puts the text in the middle, not at the right.
void DinkyGames__ShowTimeLimit(ts_Actor* ts, int thread) {
    int seconds = ts_PopInt(ts, thread);
    int centered = ts_PopInt(ts, thread) != 0;
    ts_PushInt(ts, thread, (int)new DinkyTimeLimit(seconds, centered));
}

void DinkyGames__ShowTime(ts_Actor* ts, int thread) {
    int centered = ts_PopInt(ts, thread) != 0;
    ts_PushInt(ts, thread, (int)new DinkyTime(centered));
}

void DinkyGames__GetTime(ts_Actor* ts, int thread) {
    DinkyTimer* timer = (DinkyTimer*)ts_PopInt(ts, thread);
    ts_PushFloat(ts, thread, timer->GetTime());
}

void DinkyGames__StopTimer(ts_Actor* ts, int thread) { ((DinkyTimer*)ts_PopInt(ts, thread))->Stop(); }

void DinkyGames__GetScore(ts_Actor* ts, int thread) { ts_PushFloat(ts, thread, lbl_8040641C[ts_PopInt(ts, thread)]); }

void DinkyGames__SetScore(ts_Actor* ts, int thread) {
    int player = ts_PopInt(ts, thread);
    lbl_8040641C[player] = ts_PopFloat(ts, thread);
}

// Arguments: player, score to reach. The text is in the corner of the player's view.
void DinkyGames__ShowScore(ts_Actor* ts, int thread) {
    int player = ts_PopInt(ts, thread);
    int goal = ts_PopInt(ts, thread);
    if (gLevels[gWorld->setup->level].flags & LEVEL_SPLIT_SIDE_BY_SIDE)
        new DinkyScore(player, player * 300 + 32, 32, 1.0f, lbl_803A150C[player], goal);
    else
        new DinkyScore(player, 32, player * 240 + 32, 1.0f, lbl_803A150C[player], goal);
}

void DinkyGames__ShowScoreWithIcon(ts_Actor* ts, int thread) {
    int player = ts_PopInt(ts, thread);
    DinkyScoreWithIcon* score = new DinkyScoreWithIcon(player, player * 500 + 55, 40, 1.0f, lbl_803A150C[player]);
    score->textures = (void*)dblLoad("worlds\\d_phnx\\meters.dbl", 0, 0);
    score->MakeIcon(player);
}

// Arguments: DinkyLap, lap from 0.
void DinkyGames__SetLap(ts_Actor* ts, int thread) {
    int counter = ts_PopInt(ts, thread);
    DinkyLap__SetLap(counter, ts_PopInt(ts, thread));
}

// Arguments: player, number of laps.
void DinkyGames__ShowLap(ts_Actor* ts, int thread) {
    int player = ts_PopInt(ts, thread);
    int numLaps = ts_PopInt(ts, thread);
    ts_PushInt(ts, thread, (int)new DinkyLap(32, player * 240 + 190, lbl_803A150C[player], numLaps, 1.0f));
}

void DinkyGames__ShowGoingWrongWay(ts_Actor* ts, int thread) {
    int player = ts_PopInt(ts, thread);
    ts_PushInt(ts, thread, (int)new DinkyGoingWrongWay(320, player * 240 + 120, 0xFF2020FF, 1.5f));
}

// The argument is the result: 0 or 1 for the player who won, 2 for a win and 3 for a defeat of a single player, 4 for a
// tie. Shows the message, plays the line of the winner's character and counts the win.
void DinkyGames__ShowWinLossMessage(ts_Actor* ts, int thread) {
    char text[0x40];
    int winner = 0;
    int result = ts_PopInt(ts, thread);
    switch (result) {
    case 4:
        sprintf(text, "Tie Game");
        gGame->dinkyTemple->lastWinner = 2;
        winner = 2;
        break;
    case 0:
    case 1:
        sprintf(text, "Player %d Wins", result + 1);
        gGame->dinkyTemple->lastWinner = result;
        winner = result;
        break;
    case 2:
        sprintf(text, "You Win");
        gGame->dinkyTemple->lastWinner = winner;
        break;
    case 3:
        sprintf(text, "Sorry, Try Again");
        gGame->dinkyTemple->lastWinner = 1;
        winner = 1;
        break;
    }
    DinkyTemple* temple = gGame->dinkyTemple;
    if (temple->lastWinner <= 1) {
        const char* line;
        switch (temple->lastWinner == 0 ? temple->characters[0] : temple->characters[1]) {
        case 0:
        default: line = "tak_080a"; break;
        case 1: line = "JBV_080"; break;
        case 2: line = "LOK_080a"; break;
        case 3: line = "jib_080"; break;
        case 4: line = "FLO_080"; break;
        case 5: line = "FAU_080"; break;
        case 6: line = "DJU_080"; break;
        case 7: line = "TLA_080"; break;
        }
        if (gGame->twoPlayers || gGame->dinkyTemple->lastWinner == 0) CWorld__PlayVoiceOver(gWorld, line, 1);
    }
    if (gGame->dinkyTemple->lastWinner == 0) gGame->dinkyTemple->numWins[0]++;
    if (gGame->dinkyTemple->lastWinner == 1) gGame->dinkyTemple->numWins[1]++;
    new DinkyMessage(text, 320, 220, lbl_803A150C[winner], 1.0f, -1.0f);
}

// The argument is the round, from 0. The message stays for two seconds.
void DinkyGames__ArenaShowRound(ts_Actor* ts, int thread) {
    char text[0x40];
    sprintf(text, "Round %d", ts_PopInt(ts, thread) + 1);
    new DinkyMessage(text, 320, 220, 0xFF1010FF, 2.0f, 2.0f);
}

// Deletes all elements of the display.
void DinkyGames__CleanMenus() { DinkyHud__Clear(); }

// Whether the actor has the name, in upper or lower case.
void DinkyGames__IsTriggerBoxName(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    int owned = 1;
    char* name = ts_PopString(ts, thread, &owned);
    ts_PushInt(ts, thread, strcasecmp(name, actor->ts->info->name) == 0);
}

// Pushes the number of active enemies that are not dying.
void DinkyGames__GetEnemyCount(ts_Actor* ts, int thread) {
    int count = 0;
    for (ActorListNode* node = gActorMgr->all.head; node; node = node->next) {
        CActor* actor = node->actor;
        if (actor->active && IsType(actor, kClass_Enemy) && ((CEnemy*)actor)->state != kEnemyStateDying) count++;
    }
    ts_PushInt(ts, thread, count);
}

// Pushes 200 for the snowboard race, 201 for the air time, 202 for the sandboard tricks, 0 in other levels.
void DinkySnow__GetGameMode(ts_Actor* ts, int thread) {
    switch (gWorld->setup->level) {
    case LEVEL_D_SNOW: ts_PushInt(ts, thread, 200); break;
    case LEVEL_D_SNOWTRICK: ts_PushInt(ts, thread, 201); break;
    case LEVEL_D_SANDAIR: ts_PushInt(ts, thread, 202); break;
    default: ts_PushInt(ts, thread, 0); break;
    }
}

// Scales the model of a player to the size of the chosen character. The argument is the player.
void DinkyPhoenix__CheckAvatarForScaling(ts_Actor* ts, int thread) {
    unsigned int i = ts_PopInt(ts, thread);
    CAvatar* player = gWorld->GetPlayer(i);
    switch (gGame->characters[i]) {
    case CHARACTER_LOK: PreScale(player->ts->mtx, 0.8f); break;
    case CHARACTER_JB: PreScale(player->ts->mtx, 1.2f); break;
    case CHARACTER_JIBOLBA: PreScale(player->ts->mtx, 1.1f); break;
    case CHARACTER_FLORA: PreScale(player->ts->mtx, 1.1f); break;
    case CHARACTER_FAUNA: PreScale(player->ts->mtx, 1.1f); break;
    case CHARACTER_DEADJUJU: PreScale(player->ts->mtx, 0.7f); break;
    case CHARACTER_TLALOC: PreScale(player->ts->mtx, 0.8f); break;
    }
}
}

// Script natives for the health meters of the Dinky fights and for the phoenix fight.
#define OWNS_8001E17C
#include "game/functions.h"
#include "math/geom.h"
#include "game/actor.h"
#include "game/actor_mgr.h"
#include "game/actor_types.h"
#include "game/avatar.h"
#include "game/files.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/pickups.h"
#include "game/script.h"
#include "game/world.h"

extern "C" {
extern S32 lbl_80405F88;                            // state of the random numbers

// Starts the display with the meter of the first player only.
void DinkMeters__ArenaStart() {
    delete gDinkMeters;
    gDinkMeters = new DinkMeters;
    DatabaseFile* textures = (DatabaseFile*)dblLoad("worlds\\d_phnx\\meters.dbl", 0, 0);
    DinkMeters* meters = gDinkMeters;
    meters->textures = textures;
    DinkMeters__CreateArena((char*)meters);
}

void DinkMeters__ArenaEnd() {
    if (gDinkMeters) {
        delete gDinkMeters;
        gDinkMeters = 0;
    }
}

void DinkMeters__ArenaUpdate() {
    DinkMeters* meters = gDinkMeters;
    if (meters) {
        CAvatar* player = gWorld->GetPlayer(0);
        meters->meters[0].value = player->health / player->maxHealth;
        DinkMeters__UpdateArena((char*)meters);
    }
}

// Starts the display with two meters in levels for two players, otherwise with three.
void DinkMeters__FightStart() {
    delete gDinkMeters;
    gDinkMeters = new DinkMeters;
    DatabaseFile* textures = (DatabaseFile*)dblLoad("worlds\\d_phnx\\meters.dbl", 0, 0);
    DinkMeters* meters = gDinkMeters;
    meters->textures = textures;
    DinkMeters__CreateFight((char*)meters);
}

void DinkMeters__FightEnd() {
    if (gDinkMeters) {
        delete gDinkMeters;
        gDinkMeters = 0;
    }
}

void DinkMeters__FightUpdate() {
    DinkMeters* meters = gDinkMeters;
    if (meters) {
        CWorld* world = gWorld;
        CAvatar* player = world->GetPlayer(0);
        CGameMgr* game = gGame;
        meters->meters[0].value = player->health / player->maxHealth;
        if (game->IsTwoPlayerLevel(world->setup->level)) {
            CAvatar* second = gWorld->GetPlayer(1);
            gDinkMeters->meters[1].value = second->health / second->maxHealth;
        }
        DinkMeters__UpdateFight((char*)gDinkMeters);
    }
}

// The argument is the index of the meter.
void DinkMeters__FightSetToZero(ts_Actor* ts, int thread) {
    int i = ts_PopInt(ts, thread);
    DinkMeters* meters = gDinkMeters;
    if (meters) {
        meters->meters[i].value = 0.0f;
        DinkMeters__UpdateFight((char*)meters);
    }
}

// Arguments: actor, value, picture, count, side. For an avatar in the phoenix fight, shows count copies of a picture at
// the meter of a side. For Pinz and Needlz, sets the second or third meter to value.
void DinkMeters__UpdateMeters(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    float value = ts_PopFloat(ts, thread);
    int picture = ts_PopInt(ts, thread);
    int count = ts_PopInt(ts, thread);
    int side = ts_PopInt(ts, thread);
    DinkMeters* meters = gDinkMeters;
    if (meters) {
        if (IsType(actor, kClass_Avatar)) {
            if (gWorld->setup->level == LEVEL_D_PHNX) DinkMeters__SetCells((char*)meters, count, picture, side);
        } else if (IsType(actor, kClass_Simple)) {
            if (((CSimple*)actor)->actorType == ACTOR_PINZ) meters->meters[1].value = value;
            else if (((CSimple*)actor)->actorType == ACTOR_NEEDLZ) meters->meters[2].value = value;
        }
    }
}

void DinkPhoenix__IsActorSunSprite(ts_Actor* ts, int thread) {
    int isSunSprite = 0;
    CActor* actor = ts_PopActor(ts, thread, 1);
    if (actor && IsType(actor, kClass_Simple)) isSunSprite = ((CSimple*)actor)->actorType == ACTOR_SUNSPRITE;
    ts_PushInt(ts, thread, isSunSprite);
}

// Pushes the position of a random one of the named points name1 to name10; the list ends at the first missing number.
// With the second argument the point nearest to the actor is left out.
void DinkPhoenix__FindRandomNamedPoint(ts_Actor* ts, int thread) {
    Vec3f result(0.0f, 0.0f, 0.0f);
    int unused;             // keeps its place on the stack
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    int skipNearest = ts_PopInt(ts, thread) != 0;
    int count = 0;
    Vec3f points[10];
    if (count <= 9) do {    // a while loop comes out in another order
        char pointName[0x100];
        sprintf(pointName, "%s%d", name, count + 1);
        Vec3f* point = NamedPoint__FindByName((char*)&gDataPath, pointName, 0);
        if (!point) break;
        points[count++] = *point;
    } while (count <= 9);
    if (skipNearest) {
        CActor* self = ts->actorInfo.actor;
        float best = 3.39e38f;
        int nearest = -1;
        int i;
        for (i = 0; i < count; i++) {
            Vec3f d = points[i] - self->pos;
            float distance = LenSq(d);
            if (distance < best) { best = distance; nearest = i; }
        }
        for (i = nearest + 1; i < count; i++) points[i - 1] = points[i];
        count--;
    }
    Vec3f* r = &result;
    result = points[Rand__RangeInt(&lbl_80405F88, 0, count - 1)];
    if (owned && name) delete[] name;
    ts_PushFloat(ts, thread, result.x);
    ts_PushFloat(ts, thread, r->y);
    ts_PushFloat(ts, thread, r->z);
}

// Pushes a random sun sprite, or 0. There is only room for six of them.
void DinkPhoenix__FindSunspriteTarget(ts_Actor* ts, int thread) {
    CActor* found[6];
    int count = 0;
    ActorListNode* node = gActorMgr->protagonists.head;
    while (node) {
        CActor* actor = node->actor;
        if (IsType(actor, kClass_Pickup) && ((CPickup*)actor)->actorType == ACTOR_SUNSPRITE) found[count++] = actor;
        node = gActorMgr->protagonists.Next(node);
    }
    CActor* target = 0;
    if (count) target = found[Random__IntBelow(count)];
    ts_PushInt(ts, thread, (int)target);
}

// Pushes bit 2 of the script flags of an actor.
void DinkPhoenix__IsPhoenixOnFire(ts_Actor* ts, int thread) {
    CActor* phoenix = ts_PopActor(ts, thread, 0);
    ts_PushInt(ts, thread, (phoenix->ts->scriptFlags >> 2) & 1);
}

void DinkPhoenix__KillMissiles() {
    ActorListNode* node = gActorMgr->all.head;
    while (node) {
        CActor* actor = node->actor;
        if (actor && IsType(actor, kClass_Missile)) CActor__MarkForDeath(actor, 0.0f);
        node = gActorMgr->all.Next(node);
    }
}

// The argument is the number of the winner, 1 or 2; 0 stands for 2.
void DinkMeters__ShowWhoWon(ts_Actor* ts, int thread) {
    int winner = ts_PopInt(ts, thread);
    DinkMeters* meters = gDinkMeters;
    if (meters) {
        if (winner == 0) winner = 2;
        DinkMeters__ShowWhoWon_800F18B4((char*)meters, winner);
    }
}

// Sets up the two texts of ShowWhoWon.
void DinkMeters__CreateWhoWon() {
    if (gDinkMeters) DinkMeters__CreateWhoWon_800F176C((char*)gDinkMeters);
}
}

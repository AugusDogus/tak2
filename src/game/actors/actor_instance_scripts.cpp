// Script natives that change the model instance of an actor: point lights, bone chains and flags.
#define OWNS_801DF968
#include "game/functions.h"
#include "game/actor.h"
#include "game/chain.h"
#include "game/script.h"

extern "C" {
// Turning it on also turns on the other lights and sets their scale.
void Actor__EnablePointLighting(ts_Actor* ts, int thread) {
    int on = ts_PopInt(ts, thread);
    CActor__EnablePointLighting((char*)ts_PopActor(ts, thread, 0), on);
}

// The names of the two functions of BoneChainSet are the wrong way round: ActivateAll disables the chains.
void Actor__DisableChains(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    BoneChainSet__DeactivateAll((char*)actor->chains);
}

void Actor__EnableChains(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    BoneChainSet__ActivateAll((char*)actor->chains);
}

void Actor__ResetChains(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    BoneChainSet* chains = actor->chains;
    if (chains) BoneChainSet__ResetAll(chains);
}

// Sets flags of the instance: kInstanceHidden and so on.
void Actor__SetInstanceU16Flags(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    int flags = ts_PopInt(ts, thread);
    actor->ts->flags |= flags;
}

void Actor__ClearInstanceU16Flags(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    U16 flags = ts_PopInt(ts, thread);
    actor->ts->flags &= ~flags;
}
}

#ifndef GAME_ACTOR_H
#define GAME_ACTOR_H
// Actors: what is placed on the stage with a model and scripts, and the lists that update them.
#include "game/actor_base.h"
#include "game/collision.h"
#include "game/actor_list.h"
#include "game/protagonist.h"

class CActorMgr;

extern "C" {
extern GP(CActorMgr) gActorMgr;
extern S32 gActorSerial;            // CActor::serial of the next actor
extern S32 gEventActorRemoved;            // EVENT_ACTOR_REMOVED once the world has started, sent to the groups in CActor::deathEvents
}

#endif

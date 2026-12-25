#ifndef GAME_INLINE_SCRIPT_ACTOR_H
#define GAME_INLINE_SCRIPT_ACTOR_H
#include "game/functions.h"
#include "game/script.h"

// The actor that a script instance belongs to.
extern "C" inline CActor* ts_GetActor(ts_Actor* ts) { return ts->actorInfo.actor; }

#endif

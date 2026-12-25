#ifndef GAME_INLINE_ACTOR_H
#define GAME_INLINE_ACTOR_H
// Not in game/actor_base.h: the number of its constant would change the code of other files (docs/source_layout.md, Order and constants).
#include "game/actor_base.h"

inline void CActor::Stop()
{
    vel.Zero();
    angVel.Zero();
}

#endif

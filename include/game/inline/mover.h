#ifndef GAME_INLINE_MOVER_H
#define GAME_INLINE_MOVER_H
// Small helpers of CMover.
#include "game/floater.h"
#include "game/script.h"

// The scripts of the mover are told as well.
static inline void SetOnGround(CMover* self, int on)
{
    self->onGround = on;
    if (on) self->ts->scriptFlags |= TS_ON_GROUND;
    else self->ts->scriptFlags &= ~TS_ON_GROUND;
}

static inline void SetHeight(CMover* self, float y)
{
    SetY(self->CActor::pos, y);
    self->UpdateObbCenter();
}
#endif

// The limit on how fast the focus of the FollowCamera moves.
#define OWNS_800FF4B0
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/script.h"

// Pulls the wanted focus p in when it is too far from the focus of the last step: at most speed * dt times the distance to it.
// Does nothing while the script flag 0x200 of the target is set.
extern "C" void FollowCamera__LimitFocusStep(FollowCamera* self, Vec3f* p, float dt)
{
    Vec3f d, n;
    d = *p - self->focus;
    float len = d.Length();
    float dist = Abs(len);
    n = *p - self->focus;
    if (Normalize(n) && !(self->target->ts->scriptFlags & 0x200)) {
        float step = self->speed * dt * dist;
        if (Abs(len) > step) {
            if (len < 0.0f)
                *p = self->focus - n * step;
            else
                *p = self->focus + n * step;
        }
    }
}

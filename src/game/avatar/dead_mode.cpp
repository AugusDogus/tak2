// The mode of a dead avatar with its only state, the bilinear lookup in square maps, and the empty virtuals that all modes and states share.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/collision.h"
#include "game/engine.h"
#include "game/offset.h"
#include "game/pool.h"
#include "game/query.h"
#include "game/script.h"
#include "game/water.h"

AvatarDeadState::AvatarDeadState(CAvatar* avatar) : AvatarState(avatar) {}

// Falls until it meets the ground. An avatar that died while swimming sinks slowly instead, 0.1 units per second.
// At stopTime the script gets label 1, for which CAvatar::PreUpdate waits.
void AvatarDeadState::Step(F32 dt)
{
    if (((AvatarDeadMode*)avatar->CurrentMode())->previous == AVATAR_MODE_SWIM) {
        static Vec3f sinkVelocity(0.0f, -0.1f, 0.0f);
        avatar->CActor::pos = avatar->stepPos + sinkVelocity * dt;
        return;
    }
    if (landed == 0) {
        CQueryXZ query;
        query.includeMask = kLayerWorld;
        query.Above(avatar->CActor::pos, 0.25f);
        if (CastQuery(&query)) {
            Vec3f& pos = avatar->CActor::pos;
            float ground = query.end.y;
            if (pos.y - 0.1f < ground) {
                pos.y = ground;
                landed = 1;
            }
        }
        if (landed == 0) {
            avatar->vel.y = -avatar->tuning.Gravity * dt + avatar->stepVel.y;
            avatar->CActor::pos = avatar->stepPos + avatar->vel * dt;
        }
    }
    if (gTime.prevTime > stopTime) {
        avatar->ts->threads[TS_THREAD_ANIM]->label = 1;
        stopTime = 3.39e+38f;   // never again
    }
}

AvatarDeadMode::AvatarDeadMode(CAvatar* avatar) : AvatarMode(avatar), state(avatar) { previous = AVATAR_MODE_NONE; }

AvatarState* AvatarDeadMode::Begin()
{
    CAvatar__SetInputMap(avatar, 0);
    AvatarDeadState* s = &state;     // the same as s->Begin()
    s->landed = 0;
    s->stopTime = gTime.prevTime + 5.0f;
    return s;
}

void AvatarDeadMode::End() { previous = AVATAR_MODE_NONE; }

// Takes over when the avatar is dead, except while it floats. Remembers the mode in which the avatar died.
int AvatarDeadMode::WantsControl()
{
    int mode = avatar->mode;
    if (mode == AVATAR_MODE_FLOAT) return 0;
    if (avatar->healthState > 2) {
        if (mode != AVATAR_MODE_DEAD) previous = mode;
        return 1;
    }
    return 0;
}

inline void AvatarDeadState::Begin()
{
    landed = 0;
    stopTime = gTime.prevTime + 5.0f;
}

inline void AvatarDeadMode::Place(Vec3f* pos, float heading) {}
inline void AvatarDeadMode::Appear() {}
inline void AvatarDeadMode::UpdateAppear() {}
inline AvatarState* AvatarDeadMode::Continue() { return &state; }

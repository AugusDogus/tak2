// The mount state in which the avatar keeps its place on a moving object.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/collision.h"
#include "math/mtx.h"

AvatarAttachedState::AvatarAttachedState(CAvatar* avatar, AvatarModeMount* mode) : AvatarMountState(avatar, mode)
{
    unk_F4 = mode;
}

static inline void Invert(Mtx44& frame)
{
    Mtx44 inverse;
    if (Matrix__InvertOrthonormal(&frame, &inverse)) frame = inverse;
}

// Remembers where the avatar is in the space of the object.
void AvatarAttachedState::Begin()
{
    ObbShape* shape = 0;
    avatar->mountShape->Get(&shape);
    Mtx44 frame;
    frame.Set(*shape->rot, *shape->pos);
    Invert(frame);
    localPos = avatar->CActor::pos * frame;
}

// Moves the avatar with the object.
void AvatarAttachedState::FollowSupport()
{
    ObbShape* shape = 0;
    avatar->mountShape->Get(&shape);
    if (shape) {
        Mtx44 frame;
        frame.Set(*shape->rot, *shape->pos);
        avatar->CActor::pos = localPos * frame;
    }
}

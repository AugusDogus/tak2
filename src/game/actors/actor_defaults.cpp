// CActor: what the virtual functions do in actors that do not override them, and the constructors of two static objects.
#include "game/functions.h"
#include "game/actor.h"

extern "C" {
extern S32 lbl_80405FE4;
extern S32 lbl_80405FE8;

// Runs before main, called with 1, 0xffff.
void fn_802577F8(int initialize, int priority)
{
    if (priority == 0xffff && initialize) {
        fn_8023E708(&lbl_80405FE4);
        fn_802567B8(&lbl_80405FE8);
    }
}
}

int CActor::CanRemove() { return 1; }

Vec3f* CActor::GetPosition() { return &pos; }

void CActor::PreUpdate() {}

void CActor::Step(F32 dt) {}

void CActor::OnMoved() {}

void CActor::DebugDrawInRect(const F32* rect) {}

void CActor::AdjustInstanceMatrix() {}

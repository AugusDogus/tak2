// CActor: what the virtual functions do in actors that do not override them, and the constructors of two static objects.
#define OWNS_80253DD4
#include "game/functions.h"
#include "game/actor.h"

extern "C" {
extern S32 lbl_80405FE4;
extern S32 lbl_80405FE8;
void fn_802567B8(S32* self);

// Runs before main, called with 1, 0xffff.
void fn_802577F8(int initialize, int priority)
{
    if (priority == 0xffff && initialize) {
        fn_8023E708((char*)&lbl_80405FE4);
        fn_802567B8(&lbl_80405FE8);
    }
}
}

int CActor::Actor_v08() { return 1; }

Vec3f* CActor::Actor_v10() { return &pos; }

void CActor::Actor_v14() {}

void CActor::Actor_v15(F32 dt) {}

void CActor::Actor_v17() {}

void CActor::Actor_v19(const F32* rect) {}

void CActor::Actor_v21() {}

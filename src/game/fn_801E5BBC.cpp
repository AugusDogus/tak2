#include "port/types.h"
extern "C" {
void fn_80209B8C(void* o);
void MathUtil__AdvanceBallisticPathTime(void* t, float dt);
void fn_801F8C58(void* o);
void CSimple_UpdateCollisionMask(void* o);
}
// Advances the transition at +0x538; when it finishes, resets the state.
extern "C" void fn_801E5BBC(char* o, float dt)
{
    if (PORT_F(S32, o, 0x250)) {
        fn_80209B8C(o);
        char* t = o + 0x538;
        if (PORT_F(S32, o, 0x538)) {
            MathUtil__AdvanceBallisticPathTime(t, dt);
            int s = PORT_F(S32, o, 0x538);
            if (!s) {
                fn_801F8C58(o);
                PORT_F(S32, o, 0x51c) = s;
                CSimple_UpdateCollisionMask(o);
            }
        }
    }
}

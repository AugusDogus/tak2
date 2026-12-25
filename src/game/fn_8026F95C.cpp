#include "port/types.h"
struct Ent {
    S32 f0;
    U8 flags;
};
struct Obj {
    char pad0[0xf0];
    GP(Ent) ents[4];
};
// Sets or clears the flag (bit 3 of the byte at +4) on the four entries (from +0xf0), or only on entry idx (-1 = all).
extern "C" void fn_8026F95C(Obj* o, int on, int idx)
{
    for (int i = 0; i < 4; i++) {
        Ent* e = o->ents[i];
        if (e && (idx == -1 || idx == i)) {
            if (on) e->flags |= 8;
            else e->flags &= 0xf7;
        }
    }
}

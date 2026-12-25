#include "port/types.h"
extern "C" int Animation__IsFinished(void* p);
struct T { char pad[0x38]; S32 f38; };
struct Ob { char pad[8]; signed char b8; char pad2[0x13]; GP(T) p1c; char pad3[0x10]; GP(S32) p30; };
extern "C" int fn_802AA77C(char* o, int k, S32* cnt) {
    GP(Ob)* tb = (GP(Ob)*)(o + 0xf0);
    Ob* e = *(GP(Ob)*)((char*)(int)tb + (k << 2));
    int f = 0;
    if (e) { if (e->p1c->f38) { *cnt = *cnt + 4; f = 1; } }
    int idx = e->p30[e->b8];
    if (Animation__IsFinished(o + (idx * 0x14 + 0x108))) { e->b8 = e->b8 - 1; return 0; }
    *cnt = *cnt - 4;
    if (f) *cnt = *cnt - 4;
    return 1;
}

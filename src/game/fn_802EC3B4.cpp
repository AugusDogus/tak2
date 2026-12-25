#include "port/types.h"
extern "C" { extern char lbl_8038B200[]; void fn_802EE134(void* p); }
struct S { S32 a, b, c, d; };
struct O { S32 a, b; GP(char) vt; S32 c, d, e, f; char pad[0x44 - 0x1c]; S s; };
extern "C" O* LevelAlo__Construct(O* o) {
    o->vt = lbl_8038B200;
    { char* p = (char*)o + 0x1c; int n = 9; do { fn_802EE134(p); p += 4; } while (n-- != 0); }
    S* s = &o->s;
    s->b = 0;
    s->a = 0;
    s->c = 1;
    s->d = 0;
    o->c = 0;
    o->d = 0;
    o->e = 0;
    o->f = 0;
    return o;
}

#include "port/types.h"
#include "game/vtab.h"
extern "C" float lbl_80383A98[];
#define VEC_ONE lbl_80383A98[0]
#include "math/vec.h"
struct Slot { char a[4]; U32 fl; Vec3f v; char d[0x24]; U32 id; char e[0x20]; };
extern "C" { extern GP(Slot) lbl_803D6228[]; }
extern "C" int fn_8028AE7C(unsigned h, Vec3f* p)
{
    Slot* s = &lbl_803D6228[0][h >> 16];
    if (s->id != h) return 0;
    s->v = *p;
    if (s->fl & 4) {
        float l = s->v.Length();
        s->v *= VEC_ONE / l;
    }
    return 1;
}

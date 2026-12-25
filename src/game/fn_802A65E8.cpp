#include "port/types.h"
struct Defs { char a[0x38]; S32 v38; };
// A script thread: its value stack holds 4-byte cells, float or int, with one type byte per cell.
struct Thread {
    char a[8]; S8 n; S8 b9; S16 h0a; S32 vc; S32 v10; S32 v14; char c[4]; GP(Defs) q; char d[0x10]; GP(F32) st; GP(U8) ty;
    int PopInt() { return *(S32*)&st[n--]; }
};
struct O { char a[0xf0]; GP(Thread) s[4]; char b[0x78]; S32 anim[4]; S32 flags[4]; S32 frame[4]; };
extern "C" void fn_802A6700(O*, int, int, unsigned, unsigned);
extern "C" int fn_802A65E8(O* o, int i, S32* pc)
{
    int start = 0;
    Thread* s = o->s[i];
    if (s && s->q->v38) *pc = *pc + 4;
    int fl = s->PopInt();
    int frame = s->PopInt();
    int anim = s->PopInt();
    if (anim != 0xffff) {
        int idx;
        switch (fl & 0x30100u) {
        case 0:
        default: idx = 0; break;
        case 0x100: idx = 1; break;
        case 0x10000: idx = 2; break;
        case 0x20000: idx = 3; break;
        }
        start = frame;
        o->anim[idx] = anim;
        o->frame[idx] = start;
        o->flags[idx] = fl;
        fn_802A6700(o, anim, start, fl, 0xffffffff);
    }
    return 0;
}

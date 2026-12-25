#include "port/types.h"
struct Defs { char a[0x38]; S32 v38; };
// A script thread: its value stack holds 4-byte cells, float or int, with one type byte per cell.
struct Thread {
    char a[8]; S8 n; S8 b9; S16 h0a; S32 vc; S32 v10; S32 v14; char c[4]; GP(Defs) q; char d[0x10]; GP(F32) st; GP(U8) ty;
    int PopInt() { return *(S32*)&st[n--]; }
};
struct O { char a[0xf0]; GP(Thread) s[4]; char b[0x78]; S32 anim[4]; S32 flags[4]; S32 frame[4]; };
extern "C" void fn_802A6700(O* o, int anim, int frame, unsigned fl, unsigned mask);
extern "C" int fn_802AA42C(O* o, int i, S32* pc)
{
    int start = 0;
    Thread* s = o->s[i];
    if (s && s->q->v38) *pc = *pc + 4;
    int mask = s->PopInt();
    int fl = s->PopInt();
    int frame = s->PopInt();
    int anim = s->PopInt();
    if (anim != 0xffff) {
        int k;
        switch (fl & 0x30100u) {
        case 0:
        default: k = 0; break;
        case 0x100: k = 1; break;
        case 0x10000: k = 2; break;
        case 0x20000: k = 3; break;
        }
        start = frame;
        o->anim[k] = anim;
        o->frame[k] = start;
        o->flags[k] = fl;
        fn_802A6700(o, anim, start, fl, mask);
    }
    return 0;
}

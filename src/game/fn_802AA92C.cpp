#include "port/types.h"
struct Defs { char a[0x38]; S32 v38; };
// A script thread: its value stack holds 4-byte cells, float or int, with one type byte per cell.
struct Thread {
    char a[8]; S8 n; char b[0x1c - 9]; GP(Defs) q; char d[0x10]; GP(F32) st; GP(U8) ty;
    int PopInt() { return *(S32*)&st[n--]; }
};
struct Track { char a[0x14]; };
struct O { char a[0xf0]; GP(Thread) s[6]; Track tracks[4]; };
extern "C" void fn_802A6700(O* o, int anim, int frame, unsigned fl, unsigned mask);
extern "C" void fn_802B02D0(Track* t, unsigned speed);
extern "C" int fn_802AA92C(O* o, int i, S32* pc)
{
    Thread* s = o->s[i];
    if (s && s->q->v38) *pc = *pc + 4;
    int mask = s->PopInt();
    int speed = s->PopInt();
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
        fn_802A6700(o, anim, frame, fl, mask);
        fn_802B02D0(&o->tracks[k], (U16)speed);
    }
    return 0;
}

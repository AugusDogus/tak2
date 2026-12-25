#include "port/types.h"
struct Defs { char a[0x20]; U32 base; char b[0x14]; S32 v38; };
struct Thread {
    char a[8]; S8 n; S8 b9; U16 h0a; U32 vc; S32 v10; S32 v14; S32 v18; GP(Defs) q; char d[0x10]; GP(U32) st; GP(U8) ty;
    unsigned Pop() { return st[n--]; }
};
struct Anim { char a[0x14]; };
struct O { char a[0xf0]; GP(Thread) s[6]; Anim anims[4]; };
extern "C" void fn_802A6700(O*, int, int, int, int);
extern "C" int fn_802B02D0(Anim*, int);
extern "C" int fn_802A6AC0(O* o, int i, S32* pc)
{
    Thread* s = o->s[i];
    if (s && s->q->v38) *pc = *pc + 4;
    int rate = s->Pop();
    unsigned flags = s->Pop();
    int b = s->Pop();
    int a = s->Pop();
    if (a != 0xffff) {
        int sel;
        switch (flags & 0x30100) {
        case 0:
        default: sel = 0; break;
        case 0x100: sel = 1; break;
        case 0x10000: sel = 2; break;
        case 0x20000: sel = 3; break;
        }
        fn_802A6700(o, a, b, flags, -1);
        fn_802B02D0(&o->anims[sel], (U16)rate);
    }
    return 0;
}

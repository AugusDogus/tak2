#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000074=1,0x92000070=0,0x92000058=2,0x92000060=6,0x9200005c=2,0x92000064=6,0x92000080=0x20,0x92000084=0,0x9200007c=0x92800000,0x80405914=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=2 PPC_POKE=0x92000074=1,0x92000070=0,0x92000058=2,0x92000060=6,0x9200005c=2,0x92000064=8,0x92000080=0x20,0x92000084=1,0x9200007c=0x92800000,0x80405914=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=10 PPC_POKE=0x92000074=1,0x92000070=0,0x92000058=2,0x92000060=6,0x9200005c=2,0x92000064=6,0x92000080=0x20,0x92000084=0,0x9200007c=0x92800000,0x80405914=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000074=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000074=1,0x92000070=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
struct G { char pad[8]; virtual void D(); virtual void S1(); virtual void S2(int, int, int, int); };
struct Rect { S32 l, t, r, b; int W() const { return r - l; } };
struct O {
    char pad[0x58];
    Rect r;
    S32 cx, cy;
    S32 i70, i74;
    char pad3[4];
    GP(char) buf;
    S32 pitch, i84;
};
extern "C" {
extern GP(G) lbl_80405914;
void* memcpy(void*, const void*, unsigned);
void fn_802C5E48(O*, char, char);
}
extern "C" int fn_802C60C0(O* o, int n)
{
    if (!o->i74 || o->i70) return 0;
    int col = o->r.l;
    int row = o->r.t;
    int bytes = (o->r.r - o->r.l) << 1;
    int last = o->r.b - n;
    int step = o->pitch * n;
    int x = col;
    int y = row;
    if (o->i84) {
        x = 0;
        y = 0;
    }
    char* p = o->buf + (x << 1) + y * o->pitch;
    if (lbl_80405914) lbl_80405914->S1();
    if (last <= o->r.t) {
        fn_802C5E48(o, ' ', 7);
    } else {
        for (; row < last; row++) {
            memcpy(p, p + step, bytes);
            p += step;
        }
        for (; row < o->r.b; row++) {
            for (; col < o->r.r; col++) {
                p[0] = ' ';
                p[1] = 7;
                p += 2;
            }
        }
    }
    if (lbl_80405914) lbl_80405914->S2(0, 0, 0x4f, 0x2a);
    return 1;
}

#include "port/types.h"
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
#include "game/vtab.h"
struct G { char pad[8]; VS1(a) virtual void S1(); virtual void S2(int, int, int, int); };
struct Rect { S32 l, t, r, b; int W() const { return r - l; } };
struct O {
    char pad[0x58];
    Rect r;
    S32 cx, cy;
    char pad2[4];
    S32 i74;
    char pad3[4];
    GP(char) buf;
    S32 pitch, i84;
};
extern "C" GP(G) lbl_80405914;
static inline void Put(char* p, char c, int a) { signed char b = a; p[0] = c; p[1] = b; }
extern "C" void fn_802C5E48(O* o, char ch, signed char attr)
{
    if (o->i74) {
        int col = o->r.l;
        int row = o->r.t;
        int skip = o->pitch - (o->r.W() << 1);
        int x = col;
        int y = row;
        if (o->i84) {
            x = 0;
            y = 0;
        }
        char* p = o->buf + (x << 1) + y * o->pitch;
        if (lbl_80405914) lbl_80405914->S1();
        for (; row < o->r.b; row++) {
            for (col = 0; col < o->r.W(); col++) {
                Put(p, ch, attr);
                p += 2;
            }
            p += skip;
        }
        if (lbl_80405914) lbl_80405914->S2(0, 0, 0x4f, 0x2a);
        o->cx = o->r.l;
        o->cy = o->r.t;
    }
}

#include "port/types.h"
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

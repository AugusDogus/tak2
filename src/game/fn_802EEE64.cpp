#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a3=0xffff
// ppcdiff-run: PPC_ARGS=a3=0x0000
// ppcdiff-run: PPC_ARGS=a3=0x0410
// ppcdiff-run: PPC_ARGS=a3=0xfbe0
// ppcdiff-run: PPC_ARGS=a3=0x841f
// ppcdiff-run: PPC_CMPVALS=1
struct C3 { unsigned char c[3]; };
struct C4 { unsigned char c[4]; };
struct O { char pad[0xf0]; C4 q[4]; };
extern "C" C3 lbl_8038A2B4;
extern "C" C3 lbl_8038A2B7;
static inline int Add(int a, int b) { int s = a + b; if (s > 255) s = 255; return s; }
extern "C" void fn_802EEE64(int unused, O* o, unsigned v) {
    C3 hi = lbl_8038A2B4;
    C3 lo = lbl_8038A2B7;
    int r = (v >> 8) & 0xf8;
    int g = (v & 0x1f) << 3;
    int b = (v >> 3) & 0xfc;
    C3* base = &lo;
    if (b > 0x7f) base = &hi;
    C4 col;
    col.c[0] = Add(base->c[0], g);
    col.c[1] = Add(base->c[1], b);
    col.c[2] = Add(base->c[2], r);
    col.c[3] = 255;
    o->q[3] = col;
    o->q[0] = col;
    o->q[1] = col;
    o->q[2] = col;
}

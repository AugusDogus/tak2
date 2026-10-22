#include "port/types.h"
struct C4 { unsigned char r, g, b, a; };
struct Q { C4 c0, c1, c2, c3; };
struct O { char pad[0x34]; S32 p34; F32 f38; };
extern "C" {
extern F32 lbl_8038A3DC[];
extern F32 lbl_8038A3E0[];
extern F32 lbl_8038A3E4[];
void fn_8029F92C(int);
void fn_8029F8F0(int);
void fn_8029F578(int, int, int, int, int, int, Q*);
}
extern "C" void fn_802F3884(O* o, float a, float b) {
    if (a < lbl_8038A3DC[0] || !(b >= o->f38)) {
        fn_8029F92C(o->p34);
        return;
    }
    Q q;
    C4& c = q.c0;
    float t = (b - o->f38) / (lbl_8038A3E0[0] - o->f38) * lbl_8038A3E4[0];
    c.b = 255; c.r = 255; c.g = 255;
    unsigned u = (unsigned)t;
    if (u > 0xff) u = 0xff;
    c.a = u;
    q.c1 = c;
    q.c2 = c;
    q.c3 = c;
    fn_8029F8F0(o->p34);
    fn_8029F578(o->p34, 0x46, 0x8000, 0x120, 0, 0, &q);
}

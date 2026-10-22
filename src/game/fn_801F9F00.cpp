#include "port/types.h"
extern "C" {
extern F32 lbl_8037CE00[];
extern F32 lbl_8037CE04[];
void fn_801FCC98(void* t);
void fn_801FAA04(void* t);
void* memset(void* p, int c, unsigned n);
}
// Base initialiser: stores the placement (x, z, extents, flags, ids), links to the owner at +0 and snaps its position when it is already close.
extern "C" void fn_801F9F00(char* t, int a, int b, int c, int d, int e, int f, int g, int h, float x, float z, float v3, float v4, float v5)
{
    int zero = 0;
    PORT_F(S32, t, 8) = zero;
    PORT_F(S32, t, 0xc) = zero;
    float k = lbl_8037CE00[0];
    char* q = t + 0x28;
    PORT_F(F32, t, 0x28) = k;
    PORT_F(F32, q, 8) = k;
    PORT_F(F32, q, 4) = k;
    char* p = t + 0x1c;
    PORT_F(F32, t, 0x1c) = x;
    PORT_F(F32, p, 8) = z;
    PORT_F(F32, p, 4) = k;
    fn_801FCC98(t);
    PORT_F(S32, t, 0x80) = e;
    PORT_F(S32, t, 0x84) = f;
    PORT_F(F32, t, 0x34) = v5;
    PORT_F(S32, t, 0x8c) = zero;
    PORT_F(F32, t, 0x38) = v5 * v5;
    fn_801FAA04(t);
    char* ow = PORT_F(char*, t, 0);
    PORT_F(F32, ow, 0x4dc) = v3;
    PORT_F(F32, t, 0x54) = v4;
    PORT_F(S32, t, 0x5c) = a;
    PORT_F(S32, t, 0x60) = b;
    PORT_F(S32, t, 0x64) = c;
    PORT_F(S32, t, 0x7c) = d;
    PORT_F(S32, t, 0x8c) = g;
    PORT_F(F32, t, 0x50) = PORT_F(F32, PORT_F(char*, t, 0), 0x4dc);
    PORT_F(S32, t, 0x9c) = h;
    PORT_F(S32, t, 0xa0) = 1;
    memset(t + 0x3c, 0, 8);
    char* ow2 = PORT_F(char*, t, 0);
    PORT_F(S32, t, 4) = zero;
    char* tp = t + 0x10;
    float l = lbl_8037CE04[0];
    if (__builtin_fabsf(PORT_F(F32, ow2, 0x34) - PORT_F(F32, t, 0x10)) < l && __builtin_fabsf(PORT_F(F32, ow2 + 0x34, 8) - PORT_F(F32, tp, 8)) < l) {
        PORT_F(F32, ow2, 0x34) = PORT_F(F32, t, 0x10);
        PORT_F(F32, PORT_F(char*, t, 0), 0x3c) = PORT_F(F32, tp, 8);
        PORT_F(S32, t, 4) = 5;
    }
}

#include "port/types.h"
extern "C" { extern const F32 lbl_8038A570[]; extern char lbl_8038A028[]; void* memset(void*, int, unsigned int); int fn_80274F60(int a, char* b, int c, int d); int fn_802B7F44(int a, int b); }
struct O { char pad[0xc]; unsigned char b0c, b0d, b0e, b0f, b10, b11; U16 h12; unsigned char b14, b15, b16, b17, b18, b19; char pad2[0x22]; S32 c3c; };
extern "C" void fn_802F69B8(O* o, int a, float f) {
    memset((char*)o + 0xc, 0, 0x2e);
    unsigned char ff = 0xff;
    o->b0e = ff;
    float v = f * lbl_8038A570[0];
    o->b0c = ff;
    o->b0d = ff;
    o->b0f = (int)v;
    if (a) {
        o->c3c = fn_80274F60(0x82, lbl_8038A028, a, 0);
        if (o->c3c) {
            unsigned char one = 1;
            o->b10 = one;
            unsigned short h = fn_802B7F44(o->c3c, 0);
            o->b19 = 0;
            o->h12 = h;
            o->b14 = 3;
            o->b17 = one;
            o->b15 = one;
            o->b16 = one;
        }
    }
}

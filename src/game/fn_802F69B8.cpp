#include "port/types.h"
extern "C" { void* memset(void*, int, unsigned int); int dblFindSection(int a, const char* b, int c, int d); int fn_802B7F44(int a, int b); }
struct Mat {
    U8 r, g, b, a;
    U8 b10, b11; U16 h12;
    U8 b14, b15, b16, b17, b18, b19;
    char pad2[0x20];
};
struct O { char pad[0xc]; Mat m; S32 c3c; };
extern "C" void fn_802F69B8(O* o, int a, float f) {
    memset(&o->m, 0, 0x2e);
    o->m.r = 255;
    o->m.g = 255;
    o->m.b = 255;
    o->m.a = (int)(f * 255.0f);
    if (a) {
        o->c3c = dblFindSection(0x82, "1000", a, 0);
        if (o->c3c) {
            o->m.b10 = 1;
            o->m.h12 = fn_802B7F44(o->c3c, 0);
            o->m.b14 = 3;
            o->m.b15 = 1;
            o->m.b16 = 1;
            o->m.b17 = 1;
            o->m.b19 = 0;
        }
    }
}

#include "port/types.h"
struct O {
    char pad[0x28];
    U16 h28, h2a;
    GP(S32) p2c;
    S32 i30;
    GP(S32) p34;
    S32 i38;
    unsigned char b3c;
};
extern "C" int dblGetItem(void*, int);
extern "C" void Database__FixupChunk97Element(O* o, void* base, GP(char)* cur) {
    o->b3c = 0;
    unsigned short n = o->h28;
    if (n) {
        o->p2c = (S32*)*cur;
        *cur = *cur + n * 4;
        for (int i = 0; i < o->h28; i++) o->p2c[i] = dblGetItem(base, o->p2c[i]);
    } else {
        o->p2c = 0;
    }
    o->i30 = 0;
    unsigned short m = o->h2a;
    if (m) {
        o->p34 = (S32*)*cur;
        *cur = *cur + m * 4;
        for (int i = 0; i < o->h2a; i++) o->p34[i] = dblGetItem(base, o->p34[i]);
    } else {
        o->p34 = 0;
    }
    o->i38 = 0;
}

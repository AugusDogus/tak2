#include "port/types.h"
struct E { U16 fl; signed char b2, b3, b4, b5, b6, b7, b8, b9, ba; char pad; };
struct Y { char pad[0x5c]; U32 mask; };
struct O { char pad[0x44ec]; S32 idx; GP(char) y; };
extern "C" {
void fn_801AB1F4(void*);
void fn_801AB210(void*);
}
#define FL (e->fl)
extern "C" void fn_801AE470(O* o)
{
    char* t = (char*)o;
    fn_801AB1F4(o);
    int x = o->idx;
    char* y = o->y;
    E* e = (E*)(y + 0x18 + x * 0xc);
    if (e->ba != 0) {
        if (e->ba == -1) ((Y*)y)->mask |= 0x80000000u >> x;
        e->b5 = 0;
        e->b2 = 0;
        e->b3 = 0;
        e->b4 = 0;
        e->fl = 0;
        e->b9 = 0;
        e->b6 = 0;
        e->b7 = 0;
        e->b8 = 0;
    }
    F32* tab = (F32*)(t + 0xec);
    F32* p = (F32*)(t + 0x98);
    p[1] = tab[0x180 + e->b2];
    p[2] = tab[0x280 + e->b3];
    p[3] = tab[0x380 + e->b4];
    p[4] = tab[0x480 + e->b5];
    S32* q = (S32*)(t + 4);
    q[2] = FL & 1;
    q[6] = (FL >> 1) & 1;
    q[8] = (FL >> 3) & 1;
    q[4] = (FL >> 2) & 1;
    q[28] = 0;
    q[26] = (FL >> 12) & 1;
    q[12] = (FL >> 8) & 1;
    q[10] = (FL >> 9) & 1;
    q[14] = (FL >> 10) & 1;
    q[16] = (FL >> 11) & 1;
    q[36] = (FL >> 4) & 1;
    q[20] = (FL >> 5) & 1;
    q[24] = 0;
    q[32] = 0;
    q[34] = 0;
    q[22] = 0;
    q[18] = (FL >> 6) & 1;
    q[30] = 0;
    fn_801AB210(o);
}

#include "port/types.h"
extern "C" { extern const F32 lbl_8038A494[]; void fn_802F449C(void* p); }
struct V { F32 x, y, z; };
extern "C" void fn_802F4530(char* o, void* src) {
    char* q = o + 0x20;
    fn_802F449C(q);
    *(GP(void)*)(o + 0xb0) = src;
    float z = lbl_8038A494[0];
    V* a = (V*)(o + 8);
    V* b = (V*)(o + 0x14);
    *(F32*)(o + 8) = z;
    a->z = z; a->y = z;
    *(F32*)(o + 0x14) = z;
    b->z = z; b->y = z;
    F32* m = *(GP(F32)*)o;
    if (m) {
        F32* d = (F32*)(o + 0x2c);
        d[0] = m[0]; d[1] = m[1]; d[2] = m[2];
        d[3] = m[4]; d[4] = m[5]; d[5] = m[6];
        d[6] = m[8]; d[7] = m[9]; d[8] = m[10];
        *(F32*)q = m[12];
        F32* qq = (F32*)q;
        qq[2] = m[14];
        qq[1] = m[13];
    }
}

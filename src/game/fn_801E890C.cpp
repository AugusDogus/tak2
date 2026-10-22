#include "port/types.h"
#include "game/vtab.h"
struct V3 {
    F32 x, y, z;
    V3() {}
    V3(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct GB { virtual void D(); VS8(a) VS1(b) virtual char* S10(int); };
extern "C" {
extern GP(GB) lbl_804055C4[];
extern const F32 lbl_8037CC44[];
extern const F32 lbl_8037CC48[];
}
extern "C" void fn_801E890C(V3* out, char* o, float f)
{
    char* pad = lbl_804055C4[0]->S10(*(S32*)(o + 0x580));
    float v;
    if (*(S32*)(pad + 0xdc))
        v = *(F32*)(pad + 0x9c);
    else
        v = lbl_8037CC44[0];
    V3 d;
    d.x = -v * f;
    d.y = lbl_8037CC44[0];
    d.z = lbl_8037CC48[0];
    char* q = pad + 4;
    if (*(S32*)(q + 8))
        d.x = f;
    if (*(S32*)(q + 0x18))
        d.x = -f;
    F32* m = (F32*)(o + 0x40);
    V3* P = (V3*)(o + 0x34);
    V3 r(d.x * m[0] + d.y * m[3] + d.z * m[6] + P->x, d.x * m[1] + d.y * m[4] + d.z * m[7] + P->y, d.x * m[2] + d.y * m[5] + d.z * m[8] + P->z);
    V3 t = r;
    *out = t;
}

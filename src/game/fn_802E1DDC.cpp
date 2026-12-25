#include "port/types.h"
#include "game/vtab.h"
struct S { S32 mode; F32 f4; F32 f8; };
struct O { char a[0x108]; S s; };
extern "C" {
extern F32 lbl_8038A05C[];
void fn_802EA668(void* p, float range, int n);
}
extern "C" void WaterMesh__SetHeightWave(O* o, int mode, float a, float b)
{
    S* s = &o->s;
    float k = lbl_8038A05C[0];
    if (a == k || b == k) mode = 0;
    s->f8 = b;
    s->mode = mode;
    s->f4 = a;
    if ((unsigned)(mode - 4) <= 1) fn_802EA668((char*)s + 0xc, a, 0x80);
}

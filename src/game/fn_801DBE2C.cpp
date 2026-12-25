#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_8037C9B0[];
int fn_802AB650(void* o, int ch);
float fn_802AB6B8(void* o, int ch);
void fn_801E26B4(char* g, Vec3f* a, Vec3f* b, Vec3f* c, float f);
}
// Passes two channel vectors, a float, and either a zero vector or the owner's vector (+0x64) to fn_801E26B4.
extern "C" void fn_801DBE2C(char* o, int ch)
{
    Vec3f A;
    Vec3f* pa = &A;
    char* g = PORT_F(char*, o, 0xc8);
    A.x = fn_802AB6B8(o, ch);
    pa->y = fn_802AB6B8(o, ch);
    pa->z = fn_802AB6B8(o, ch);
    Vec3f B;
    B.x = fn_802AB6B8(o, ch);
    B.y = fn_802AB6B8(o, ch);
    B.z = fn_802AB6B8(o, ch);
    float f = fn_802AB6B8(o, ch);
    int flag = fn_802AB650(o, ch) != 0;
    Vec3f C;
    if (flag) {
        float k = lbl_8037C9B0[0];
        C.x = k;
        C.y = k;
        C.z = k;
    } else {
        C = PORT_F(Vec3f, g, 0x64);
    }
    fn_801E26B4(g, &A, &C, &B, f);
}

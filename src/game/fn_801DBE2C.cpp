#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_8037C9B0[];
int ts_PopInt(void* o, int ch);
float ts_PopFloat(void* o, int ch);
void fn_801E26B4(char* g, Vec3f* a, Vec3f* b, Vec3f* c, float f);
}
// Passes two channel vectors, a float, and either a zero vector or the owner's vector (+0x64) to fn_801E26B4.
extern "C" void Floater__MoveToSmoothSecondsTargetVel(char* o, int ch)
{
    Vec3f A;
    Vec3f* pa = &A;
    char* g = PORT_F(char*, o, 0xc8);
    A.x = ts_PopFloat(o, ch);
    pa->y = ts_PopFloat(o, ch);
    pa->z = ts_PopFloat(o, ch);
    Vec3f B;
    B.x = ts_PopFloat(o, ch);
    B.y = ts_PopFloat(o, ch);
    B.z = ts_PopFloat(o, ch);
    float f = ts_PopFloat(o, ch);
    int flag = ts_PopInt(o, ch) != 0;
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

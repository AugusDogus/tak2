#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_8037C9AC[];
int ts_PopInt(void* o, int ch);
float ts_PopFloat(void* o, int ch);
void fn_801E26B4(char* g, Vec3f* a, Vec3f* b, Vec3f* c, float f);
}
// Passes a point (channel x, y, z), a float, and either a zero vector or the owner's vector (+0x64), plus a zero vector, to fn_801E26B4.
extern "C" void Floater__MoveToSmoothSeconds(char* o, int ch)
{
    char* g = PORT_F(char*, o, 0xc8);
    Vec3f A(ts_PopFloat(o, ch), ts_PopFloat(o, ch), ts_PopFloat(o, ch));   // g++ 2.95 pops z first (right-to-left arguments); the host must keep that order
    float f = ts_PopFloat(o, ch);
    int flag = ts_PopInt(o, ch) != 0;
    PORT_TEMP0(Vec3f, B);
    if (flag) {
        float k = lbl_8037C9AC[0];
        B.x = k;
        B.y = k;
        B.z = k;
    } else {
        B = PORT_F(Vec3f, g, 0x64);
    }
    float k2 = lbl_8037C9AC[0];
    PORT_TEMP0(Vec3f, C);
    C.x = k2;
    C.y = k2;
    C.z = k2;
    fn_801E26B4(g, &A, &B, &C, f);
}

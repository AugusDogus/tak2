#include "port/types.h"
struct M4 { F32 m[4][4]; };
struct M3 {
    F32 m[3][3];
    void Set(const M4& o)
    {
        m[0][0] = o.m[0][0]; m[0][1] = o.m[0][1]; m[0][2] = o.m[0][2];
        m[1][0] = o.m[1][0]; m[1][1] = o.m[1][1]; m[1][2] = o.m[1][2];
        m[2][0] = o.m[2][0]; m[2][1] = o.m[2][1]; m[2][2] = o.m[2][2];
    }
};
extern "C" int Skeleton__GetBoneWorldRotation(void* p, int a, M4* m);
// Fetches the 4x4 matrix of the object and stores its 3x3 rotation part in the output.
extern "C" void fn_8023BC20(char* o, int a, M3* out)
{
    PORT_TEMP0(M4, m);
    Skeleton__GetBoneWorldRotation(PORT_F(char*, PORT_F(char*, o, 0x80), 0xc), a, &m);
    out->Set(m);
}

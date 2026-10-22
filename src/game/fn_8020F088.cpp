#include "port/types.h"
extern "C" void fn_8020DA38(void* m, int a, int b, int c, int d, int e, int f, int g);
struct M3 { F32 m[9]; };
// Splits the 4x3 matrix into a 3x3 rotation and a translation (written to pos), then forwards the rest.
extern "C" void fn_8020F088(F32* m, int a, F32* pos, int b, int c, int d, int e, int f, int g)
{
    PORT_TEMP0(M3, r);   // handed to guest code
    r.m[0] = m[0];
    pos[2] = m[14];
    r.m[1] = m[1];
    r.m[2] = m[2];
    r.m[3] = m[4];
    r.m[4] = m[5];
    r.m[5] = m[6];
    r.m[6] = m[8];
    r.m[7] = m[9];
    r.m[8] = m[10];
    pos[0] = m[12];
    pos[1] = m[13];
    fn_8020DA38(&r, a, b, c, d, e, f, g);
}

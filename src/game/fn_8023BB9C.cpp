#include "port/types.h"
extern "C" void fn_802AF23C(void* p, int a, F32* m);
// Fetches the 3x4 matrix of the object and stores its 3x3 rotation part (rows of 4 skipped) in the output (9 floats).
extern "C" void fn_8023BB9C(char* o, int a, F32* out)
{
    float m[12];
    fn_802AF23C(PORT_F(char*, PORT_F(char*, o, 0x80), 0xc), a, m);
    out[8] = m[10];
    out[0] = m[0];
    out[1] = m[1];
    out[2] = m[2];
    out[3] = m[4];
    out[4] = m[5];
    out[5] = m[6];
    out[6] = m[8];
    out[7] = m[9];
}

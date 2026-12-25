#include "port/types.h"
// Writes the transpose of the 3x3 matrix; returns 1.
extern "C" int Matrix3__Transpose(F32* s, F32* d)
{
    d[0] = s[0];
    d[1] = s[3];
    d[2] = s[6];
    d[3] = s[1];
    d[4] = s[4];
    d[5] = s[7];
    d[6] = s[2];
    d[7] = s[5];
    d[8] = s[8];
    return 1;
}

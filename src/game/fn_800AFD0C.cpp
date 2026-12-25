#include "port/types.h"
extern "C" const F32 lbl_8035B6A8[];   // 0.0f
// True once the playback position (count * fraction) reached the last frame, or when the fraction is zero.
extern "C" int fn_800AFD0C(char* p)
{
    float t = PORT_F(F32, p, 0x5c);
    if (t == lbl_8035B6A8[0])
        return 1;
    S32 n = PORT_F(S32, p, 8);
    return (S32)((float)n * t) >= n - 1;
}

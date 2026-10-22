#include "port/types.h"
#include "game/vtab.h"
extern "C" int fn_80190D44(const char* a, const char* b);   // strcmp
// True when the two records differ (name or any of the four fields).
extern "C" int fn_8026557C(char* a, char* b)
{
    int r = 0;
    if (fn_80190D44(a, b) != 0 || PORT_F(S32, a, 0x20) != PORT_F(S32, b, 0x20) || PORT_F(F32, a, 0x24) != PORT_F(F32, b, 0x24) || PORT_F(S32, a, 0x28) != PORT_F(S32, b, 0x28) || PORT_F(S32, a, 0x2c) != PORT_F(S32, b, 0x2c)) r = 1;
    return r;
}

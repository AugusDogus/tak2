#include "port/types.h"
extern "C" {
extern S32 lbl_80405788;
float fn_8025BB94(int g);
}
// Scales x by the game-wide time factor.
extern "C" float fn_801CA0F4(float x)
{
    return x * fn_8025BB94(lbl_80405788);
}

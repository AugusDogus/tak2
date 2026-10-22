#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern F32 lbl_803843C0[]; }
extern "C" unsigned short fn_802AFFB4(U16* p)
{
    return (int)((float)(unsigned)*p * lbl_803843C0[0]);
}

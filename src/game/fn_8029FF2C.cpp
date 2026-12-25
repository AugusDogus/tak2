#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern S32 lbl_803D6FAC[];
int fn_8029FEEC(int);
unsigned short fn_802B7F44(int a, int b);
int TexBind__GetWidth(int id);   // takes the previous call's result, left in r3 (protoscan LEFTOVER, 2026-10-07)
}
extern "C" short fn_8029FF2C(int pa3)
{
    int r = fn_8029FEEC(pa3);
    return TexBind__GetWidth(fn_802B7F44(lbl_803D6FAC[0], r));
}

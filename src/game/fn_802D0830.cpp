#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_803852D0[];
void fn_802C81E4(void* p, int a, int b, int c, int d);
void CMenuItem_SetSize(void* p, float a, float b);
}
extern "C" void fn_802D0830(char* o, int a, int b, int c)
{
    char* p = o + 0x5e6c;
    fn_802C81E4(p, a, b, c, c);
    float k = lbl_803852D0[0];
    CMenuItem_SetSize(p, k, k);
}

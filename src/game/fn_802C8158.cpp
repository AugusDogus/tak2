#include "port/types.h"
extern "C" {
extern char lbl_80388288[];
extern F32 lbl_80385004[];
void fn_802D208C(void*);
void fn_802D6D08(void*);
void fn_802D2230(void*, void*);
}
extern "C" char* fn_802C8158(char* o)
{
    char* a = o + 0x1ac;
    fn_802D208C(o);
    char* b = o + 0x348;
    *(GP(char)*)(o + 0x198) = lbl_80388288;
    fn_802D208C(a);
    fn_802D6D08(b);
    fn_802D2230(o, a);
    fn_802D2230(o, b);
    float f = lbl_80385004[0];
    *(S32*)(o + 0x53c) = 0;
    *(F32*)(o + 0x538) = f;
    *(S32*)(o + 0x1a4) = 0;
    *(S32*)(o + 0x1a8) = 0;
    *(F32*)(o + 0x534) = f;
    return o;
}

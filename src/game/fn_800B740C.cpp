#include "port/types.h"
extern "C" int fn_800B6218(char*);
extern "C" void CEnemy_SetState(char*, int);
extern "C" int fn_800B740C(char* p)
{
    if (fn_800B6218(p)) return 1;
    switch (PORT_F(S32, p, 0x824)) {
    case 0:
        if (PORT_F(F32, p, 0x534) >= 0.0f || PORT_F(S32, p, 0x928) == 0x10 || PORT_F(S32, p, 0x928) == 0x11) return 1;
    case 5:
        CEnemy_SetState(p, 0xe);
        return 1;
    case 7:
    case 8:
        return 1;
    case 1:
        PORT_F(S32, p, 0x86c) = 0;
        return 1;
    default:
        return 0;
    }
}

#include "port/types.h"
struct Mix { char pad[0x48]; S32 slot[4]; char pad2[0x58 - 0x58]; };
struct Ch { char pad[0xe4]; S32 i0e4; GP(char) vt; };
struct IA { S32 v[1]; int& operator[](int i) { return v[i]; } };
extern "C" {
extern char lbl_803790F0[];
extern F32 lbl_80378D90[];
extern F32 lbl_80378D94[];
extern F32 lbl_80378D98[];
void fn_801AADF0(void*);
int fn_801AE2F8(void*, int, int, float, float, float);
}
extern "C" char* fn_801AE1C4(char* t, int idx, char* o)
{
    fn_801AADF0(t);
    *(GP(char)*)(t + 0xe8) = lbl_803790F0;
    for (int k = 0; k <= 16; k++) fn_801AE2F8(t, k, 0, lbl_80378D90[0], lbl_80378D94[0], lbl_80378D98[0]);
    *(S32*)(t + 0x44ec) = idx;
    *(GP(char)*)(t + 0x44f0) = o;
    *(S32*)(t + 0x44f4) = 1;
    *(S32*)(t + 0x44f8) = 0;
    *(S32*)(t + 0x44fc) = 0;
    *(S32*)(t + 0x4500) = 0;
    *(S32*)(t + 0x4504) = 0;
    IA* arr = (IA*)(o + 0x48);
    (*arr)[idx] = 0;
    *(S32*)(o + 0x58) = 1;
    *(S32*)(t + 0xe4) = 1;
    return t;
}

#include "port/types.h"
extern "C" GP(char) lbl_80405788;
extern "C" F32 lbl_803586AC[];
extern "C" F32 lbl_803586B0[];
extern "C" char* fn_802AB73C(char*, int, S32*);
extern "C" void fn_8025DC20(char*, char*, int, float, float);
extern "C" void fn_800979A0(char* p, int i) { S32 own; char* h = fn_802AB73C(p, i, &own); fn_8025DC20(lbl_80405788, h, 1, lbl_803586AC[0], lbl_803586B0[0]); if (own && h) delete[] h; }

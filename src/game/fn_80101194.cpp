#include "port/types.h"
extern "C" F32 lbl_8035F1B0[];
extern "C" F32 lbl_8035F1B4[];
extern "C" void fn_802118D4(char*, float);
extern "C" void fn_80101194(char* p, int v) { if (v == PORT_F(S32, p, 0x148)) return; PORT_F(S32, p, 0x148) = v; if (v) fn_802118D4(p, lbl_8035F1B0[0]); else fn_802118D4(p, lbl_8035F1B4[0]); }

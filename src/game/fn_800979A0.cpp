#include "port/types.h"
extern "C" GP(char) gSound;
extern "C" F32 lbl_803586AC[];
extern "C" F32 lbl_803586B0[];
extern "C" char* ts_PopString(char*, int, S32*);
extern "C" void fn_8025DC20(char*, char*, int, float, float);
extern "C" void QueueMusic(char* p, int i) { S32 own; char* h = ts_PopString(p, i, &own); fn_8025DC20(gSound, h, 1, lbl_803586AC[0], lbl_803586B0[0]); if (own && h) delete[] h; }

#include "port/types.h"
extern "C" GP(char) gSound;
extern "C" F32 lbl_803586A8[];
extern "C" int fn_802602B8(char*, float);
extern "C" void StreamQueue__ClearPending(char*);
extern "C" void StopMusic(void) { fn_802602B8(gSound, lbl_803586A8[0]); StreamQueue__ClearPending(gSound); }

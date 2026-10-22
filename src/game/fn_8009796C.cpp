#include "port/types.h"
extern "C" GP(char) lbl_80405788;
extern "C" F32 lbl_803586A8[];
extern "C" void fn_802602B8(char*, float);
extern "C" void fn_80260538(char*);
extern "C" void fn_8009796C(void) { fn_802602B8(lbl_80405788, lbl_803586A8[0]); fn_80260538(lbl_80405788); }

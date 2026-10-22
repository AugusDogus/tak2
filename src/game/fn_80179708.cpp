#include "port/types.h"
extern "C" S32 lbl_80405F88;
extern "C" S32 lbl_803A36D8[];
extern "C" int fn_801CDEFC(S32*, int, int);
extern "C" int fn_80179708(void) { return lbl_803A36D8[fn_801CDEFC(&lbl_80405F88, 1, 14) - 1]; }

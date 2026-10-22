#include "port/types.h"
extern "C" S32 lbl_80405F88;
extern "C" int fn_801CDEFC(S32*, int, int);
extern "C" int fn_80099938(S32* p, int lo, int hi) { int r; do r = fn_801CDEFC(&lbl_80405F88, lo, hi); while (r == *p); *p = r; return r; }

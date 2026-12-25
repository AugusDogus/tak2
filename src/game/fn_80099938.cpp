#include "port/types.h"
extern "C" S32 lbl_80405F88;
extern "C" int Rand__RangeInt(S32*, int, int);
extern "C" int Game__GetNewRandomIntImpl(S32* p, int lo, int hi) { int r; do r = Rand__RangeInt(&lbl_80405F88, lo, hi); while (r == *p); *p = r; return r; }

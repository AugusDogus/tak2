#include "port/types.h"
extern "C" S32 lbl_80405F88;
extern "C" int fn_801CDEFC(S32*, int, int);
extern "C" int fn_80099988(S32* a, int n, int lo, int hi) { int tries = 0; int v; int dup; do { dup = 0; v = fn_801CDEFC(&lbl_80405F88, lo, hi); for (int i = 0; i < n; i++) if (v == a[i]) { dup = 1; break; } } while (dup && ++tries < 20); for (int i = n - 1; i > 0; i--) a[i] = a[i - 1]; a[0] = v; return v; }

#include "port/types.h"
extern "C" S32 lbl_80405F88;
extern "C" GP(char) gWorld;
extern "C" int Rand__IntInclusive(S32*, int);
extern "C" int Game__GetNewRandomIntListImpl(char*, int, int, int);
extern "C" int fn_8006D5D8(char*, int, int);
extern "C" void fn_80118E68(char*, int, int);
extern "C" void fn_80118EA8(char* p, S32* tbl, int n, char* q, int th, int x, int y, int mode) { if (Rand__IntInclusive(&lbl_80405F88, 100) >= th) return; int m = x; if (m > n - 1) m = n - 1; int i = Game__GetNewRandomIntListImpl(q, m, 0, n - 1); if (!mode) fn_8006D5D8(gWorld, tbl[i], y); else fn_80118E68(p, tbl[i], y); }

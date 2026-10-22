#include "port/types.h"
extern "C" S32 lbl_80405F88;
extern "C" GP(char) lbl_80404F64;
extern "C" int fn_801CDE94(S32*, int);
extern "C" int fn_80099988(char*, int, int, int);
extern "C" void fn_8006D5D8(char*, int, int);
extern "C" void fn_80118E68(char*, int, int);
extern "C" void fn_80118EA8(char* p, S32* tbl, int n, char* q, int th, int x, int y, int mode) { if (fn_801CDE94(&lbl_80405F88, 100) >= th) return; int m = x; if (m > n - 1) m = n - 1; int i = fn_80099988(q, m, 0, n - 1); if (!mode) fn_8006D5D8(lbl_80404F64, tbl[i], y); else fn_80118E68(p, tbl[i], y); }

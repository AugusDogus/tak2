#include "port/types.h"
struct X { virtual ~X(); };
struct A { GP(GP(X)) d; U32 n; S32 cap; S32 g; S32 clr; };
extern "C" S32 lbl_8040611C; extern "C" S32 lbl_80406118; extern "C" GP(A) lbl_80406114;
extern "C" void* Memset(void*, int, U32) asm("memset");
extern "C" void fn_803091D4(void) { if (!lbl_8040611C) return; lbl_8040611C = 0; if (lbl_80406118) { A* a = lbl_80406114; U32 n = a->n; for (U32 i = 0; i < n; i = i) { int j = (int)i; U32 m = a->n; i++; while (j < 0) j += m; while (j >= (int)m) j -= m; X* o = a->d[j]; if (o) delete o; a = lbl_80406114; } } A* a = lbl_80406114; if (a->clr && a->d) Memset(a->d, 0, a->cap * 4); a->n = 0; a = lbl_80406114; if (a->d) operator delete(a->d); a->d = 0; a->n = 0; a->cap = 0; }

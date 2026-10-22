#include "port/types.h"
struct X1 { char d[0x10]; virtual ~X1(); };
struct X2 { char d[8]; virtual ~X2(); };
extern "C" S32 lbl_804050D8;
extern "C" GP(char) lbl_80406430;
extern "C" GP(X1) lbl_80406434;
extern "C" GP(X2) lbl_80406438;
extern "C" GP(X2) lbl_8040643C;
extern "C" void fn_801CE098(char*, int);
extern "C" void fn_800E85F0(char* p, int f) { if (lbl_804050D8 == 1) { if (lbl_80406430) fn_801CE098(lbl_80406430, 3); delete lbl_80406434; delete lbl_80406438; delete lbl_8040643C; } if (--lbl_804050D8 < 0) lbl_804050D8 = 0; if (f & 1) operator delete(p); }

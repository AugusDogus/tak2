#include "port/types.h"
struct X { char d[0x34]; virtual ~X(); };
extern "C" char lbl_803674A0[];
extern "C" char lbl_80367480[];
extern "C" char lbl_80367548[];
extern "C" S32 lbl_80405078;
extern "C" GP(char) lbl_8040507C;
extern "C" void fn_800A1EAC(char*);
extern "C" void fn_801BAC74(char*);
extern "C" void fn_80201F68(char*, int);
extern "C" void fn_800A1DE4(char* p, int f) { PORT_F(GP(char), p, 0x190) = lbl_803674A0; PORT_F(GP(char), p, 0x1ac) = lbl_80367480; PORT_F(GP(char), p, 0x30) = lbl_80367548; fn_800A1EAC(p); GP(X)* e = (GP(X)*)(p + 0x588); int n = 2; do { if (*e) { delete *e; *e = 0; } e++; } while (--n); if (--lbl_80405078 == 0) { fn_801BAC74(lbl_8040507C); lbl_8040507C = 0; } fn_80201F68(p, f); }

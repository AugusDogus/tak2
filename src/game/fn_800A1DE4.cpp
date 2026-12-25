#include "port/types.h"
struct X { char d[0x34]; virtual ~X(); };
struct P { char pad[0x588]; GP(X) a[2]; };
extern "C" char lbl_803674A0[];
extern "C" char lbl_80367480[];
extern "C" char CSuspensionBridge__vtable[];
extern "C" S32 lbl_80405078;
extern "C" GP(char) lbl_8040507C;
extern "C" void fn_800A1EAC(void);
extern "C" int MemFree(char*);
extern "C" void CSimple__dtor(char*, int);
extern "C" void CSuspensionBridge__dtor(char* p, int f) { PORT_F(GP(char), p, 0x190) = lbl_803674A0; PORT_F(GP(char), p, 0x1ac) = lbl_80367480; PORT_F(GP(char), p, 0x30) = CSuspensionBridge__vtable; fn_800A1EAC(); for (int i = 0; i < 2; i++) if (((P*)p)->a[i]) { delete ((P*)p)->a[i]; ((P*)p)->a[i] = 0; } if (--lbl_80405078 == 0) { MemFree(lbl_8040507C); lbl_8040507C = 0; } CSimple__dtor(p, f); }

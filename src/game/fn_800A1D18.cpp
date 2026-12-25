#include "port/types.h"
struct P { char pad[0x588]; GP(char) a[2]; };
struct Blk { S32 a; char r[0x604]; };
extern "C" char lbl_803C5DBC[];
extern "C" char lbl_803674A0[];
extern "C" char lbl_80367480[];
extern "C" char CSuspensionBridge__vtable[];
extern "C" S32 lbl_80405078;
extern "C" GP(Blk) lbl_8040507C;
extern "C" char* fn_80201DFC(char*, char*);
extern "C" void fn_800A1EA8(void);
extern "C" Blk* MemAlloc(int, int);
extern "C" char* CSuspensionBridge__ctor(char* p) { fn_80201DFC(p, lbl_803C5DBC); PORT_F(GP(char), p, 0x190) = lbl_803674A0; PORT_F(GP(char), p, 0x1ac) = lbl_80367480; PORT_F(GP(char), p, 0x30) = CSuspensionBridge__vtable; { int n = 1; do { } while (n-- != 0); } fn_800A1EA8(); for (int i = 0; i < 2; i++) ((P*)p)->a[i] = 0; if (!lbl_80405078) { lbl_8040507C = MemAlloc(0xc10, 8); for (int i = 0; i < 2; i++) lbl_8040507C[i].a = 0; } lbl_80405078++; return p; }

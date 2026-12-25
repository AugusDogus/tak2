#include "port/types.h"
struct R { char name[0x14]; S32 h; char pad[0x28]; char* Name() { return name; } };
struct P { char pad[0xa8]; R r[8]; };
extern "C" GP(char) lbl_80406430;
extern "C" int EnumTable__ResolveName(char*, char*, int, int);
extern "C" int fn_800E93D0(P* p, int i) { int r = EnumTable__ResolveName(lbl_80406430, p->r[i].Name(), p->r[i].h, 0x14); p->r[i].h = r; return r; }

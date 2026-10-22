#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0xc]; VS4(a) virtual int F(); };
extern "C" GP(char) lbl_8040572C;
extern "C" char* fn_8021467C(char*, int);
extern "C" int fn_800FE9A8(char*);
extern "C" void fn_802AB564(char*, int, int);
extern "C" void fn_80116020(char* p, int i) { int v; if (PORT_F(GP(V), lbl_8040572C, 0x80)->F() == 10) v = fn_800FE9A8(fn_8021467C(lbl_8040572C + 0x70, 10)); else v = 0; fn_802AB564(PORT_F(GP(char), p, 0x80), i, v); }

#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0xe8]; VS5(a) virtual int F(int, int); };
extern "C" S32 lbl_80405658;
extern "C" int fn_801AE3B4(V* p, int a, int b, int c) { if (!p->F(b, c)) return 0; PORT_F(S32, p, 0x44f8) = lbl_80405658 + a; return 1; }

#include "port/types.h"
#include "game/vtab.h"
struct V { virtual void F(); };
struct E { S32 a, b; };
extern "C" E lbl_8035FF84[];
extern "C" int fn_80054618(char*, int, int);
extern "C" void fn_80119B44(char* p) { if (!PORT_F(S32, p, 0)) return; E* e = lbl_8035FF84; int o = 0; do { if (PORT_F(GP(V), PORT_F(GP(char), p, 0) + 4, o) && fn_80054618(PORT_F(GP(char), p, 4), e->a, e->b)) PORT_F(GP(V), PORT_F(GP(char), p, 0) + 4, o)->F(); e++; o += 0xc; } while (e <= &lbl_8035FF84[18]); }

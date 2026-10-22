#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; VS1(a) virtual void F(S32*); };
extern "C" GP(char) lbl_80405948;
extern "C" float fn_802DD1A8(char*, int);
extern "C" void fn_8014E92C(char* p) { if (PORT_F(S32, p, 0x5c4) == -1) return; S32 v; PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x3d4)->F(&v); int x = v; if (x == PORT_F(S32, p, 0x5c4)) PORT_F(F32, p, 0x5c0) = fn_802DD1A8(lbl_80405948, x) - PORT_F(F32, p, 0x5c8); }

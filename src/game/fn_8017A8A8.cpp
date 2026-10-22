#include "port/types.h"
#include "game/vtab.h"
struct Q { S32 a, b; };
struct V { char pad[4]; virtual void F(char*); };
extern "C" Q lbl_803660C4[];
extern "C" void fn_8017A8A8(char* p) { Q q = lbl_803660C4[0]; char* s = p + 0xf8; PORT_F(S32, p, 0xf4) = 1; PORT_F(Q, s, 0xc) = q; PORT_F(GP(char), s, 8) = p; PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x400) = s; PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x400)->F(p + 0xf4); PORT_F(GP(char), p, 8) = p + 0x114; }

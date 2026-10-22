#include "port/types.h"
#include "game/vtab.h"
struct Q { S32 a, b; };
struct Buf { S32 w[6]; };
struct V { char pad[4]; virtual void F(Buf*); };
extern "C" Q lbl_8035F498[];
extern "C" void fn_80109420(char* p) { Q q = lbl_8035F498[0]; char* s = p + 0x120; int z = 0; PORT_F(GP(char), s, 8) = p; PORT_F(Q, s, 0xc) = q; PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x3e4) = s; Buf b; b.w[3] = z; PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x3e4)->F(&b); PORT_F(S32, p, 0x174) = z; PORT_F(GP(char), p, 0xec) = p + 0x110; }

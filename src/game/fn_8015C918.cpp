#include "port/types.h"
#include "game/vtab.h"
struct P8 { S32 a, b; };
struct V { char pad[4]; virtual void F(char*); };
extern "C" P8 lbl_80364B4C;
extern "C" F32 lbl_80364B54[]; extern "C" F32 lbl_80364B58[];
extern "C" void fn_8015C918(char* p) { char* s = p + 8; PORT_F(GP(char), p, 8) = p + 0x120; PORT_F(GP(char), s, 0xe4) = p + 0x110; PORT_F(GP(char), s, 0x54) = p + 0x160; PORT_F(GP(char), s, 0x58) = p + 0x170; PORT_F(GP(char), s, 0x30) = p + 0x150; PORT_F(GP(char), s, 0x34) = p + 0x140; char* t = p + 0x180; PORT_F(P8, t, 0xc) = lbl_80364B4C; PORT_F(GP(char), t, 8) = p; PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x3fc) = t; PORT_F(S32, p, 0x1cc) = 0; PORT_F(U32, p, 0x1c4) &= ~0x40000000; for (int i = 0; i < 15; i++) PORT_F(S32, PORT_F(GP(char), p, 0) + 0x614c, i * 4) = 0; PORT_F(S32, p, 0x1c8) = 0; float k = lbl_80364B54[0]; PORT_F(F32, p, 0x1b0) = k; PORT_F(F32, p, 0x1bc) = lbl_80364B58[0]; PORT_F(F32, p, 0x1a8) = k; PORT_F(F32, p, 0x1ac) = k; PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x3fc)->F(p + 0x1b0); }

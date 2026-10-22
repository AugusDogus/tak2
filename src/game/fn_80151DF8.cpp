#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; VS5(a) virtual void F5(); virtual void F6(); };
extern "C" F32 lbl_80364100[];
extern "C" V* fn_80151DF8(char* p) { int b = 0; char* m = PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bf8); if (PORT_F(S32, m, 0x1b0) == 0xe || PORT_F(S32, m, 0x1b8) == 0xe || PORT_F(F32, m, 0xc0) > lbl_80364100[0]) b = 1; if (b) PORT_F(GP(char), p, 0xc) = p + 0x354; b = 0; m = PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bf8); if (PORT_F(S32, m, 0x1b0) == 10 || PORT_F(S32, m, 0x1b8) == 10 || PORT_F(F32, m, 0x90) > lbl_80364100[0]) b = 1; if (b) PORT_F(GP(char), p, 0xc) = p + 0x1bc; else PORT_F(GP(char), p, 0xc) = p + 0x4c4; if (PORT_F(GP(V), p, 0xc) != PORT_F(GP(V), p, 8)) { PORT_F(GP(V), p, 8)->F6(); PORT_F(GP(V), p, 0xc)->F5(); PORT_F(GP(V), p, 8) = PORT_F(GP(V), p, 0xc); } return PORT_F(GP(V), p, 8); }

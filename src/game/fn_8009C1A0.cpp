#include "port/types.h"
struct E { S32 a; S32 k; char pad[0x58]; };
extern "C" E lbl_80358C2C[];
extern "C" void fn_8009C20C(char*);
extern "C" void fn_8009C1A0(char* p, int v) { int c = PORT_F(S32, p, 0x5dc); PORT_F(S32, p, 0x644) = v; if (!c && PORT_F(S32, p, 0x5d8) != -1) PORT_F(GP(E), p, 0x5dc) = &lbl_80358C2C[PORT_F(S32, p, 0x5d8)]; if (PORT_F(GP(E), p, 0x5dc)->k == 1 && PORT_F(S32, p, 0x644) > 0) fn_8009C20C(p); }

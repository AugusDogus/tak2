#include "port/types.h"
extern "C" F32 lbl_80364AD0[];
extern "C" F32 lbl_80364AD4[];
extern "C" void CActor_MarkForDeath(char*, float);
extern "C" void fn_80130734(char*);
extern "C" void fn_8015C1E8(char* p, int k, int x, int y) { switch ((unsigned)(U16)k) { case 0x23: if (y != PORT_F(S32, p, 0x120)) break; goto clear; case 0xfd: if (PORT_F(GP(char), p, 0x120)) CActor_MarkForDeath(PORT_F(GP(char), p, 0x120), lbl_80364AD0[0]); clear: PORT_F(S32, p, 0x120) = 0; fn_80130734(PORT_F(GP(char), p, 0xf0)); break; case 0x15e: { char* g = PORT_F(GP(char), p, 0) + 0x22c; PORT_F(F32, g, 0x20) = PORT_F(F32, g, 0xc); char* h = PORT_F(GP(char), p, 0); PORT_F(GP(char), h, 0x25c) = h + 0x234; break; } case 0x15f: { PORT_F(F32, PORT_F(GP(char), p, 0), 0x24c) = lbl_80364AD4[0]; char* h = PORT_F(GP(char), p, 0); PORT_F(GP(char), h, 0x25c) = h + 0x248; break; } } }

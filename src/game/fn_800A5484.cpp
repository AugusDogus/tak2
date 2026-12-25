#include "port/types.h"
#include "game/vtab.h"
struct V { VS1(a) virtual float F(char*); };
extern "C" F32 lbl_8035A644[];
extern "C" F32 lbl_8035A648[];
extern "C" S32 lbl_803D6A94[];
extern "C" GP(V) gWorldObj3818;
extern "C" void fn_800A5484(char* p) { if (PORT_F(F32, p, 0x764) != lbl_8035A644[0] && PORT_F(S32, PORT_F(GP(char), PORT_F(GP(char), p, 0x80), 0x94), 0xc) == lbl_803D6A94[0] && !(gWorldObj3818->F(p + 0x34) >= lbl_8035A648[0])) PORT_F(U32, p, 0x768) |= 0xc0000000; else PORT_F(U32, p, 0x768) &= ~0x40000000; }

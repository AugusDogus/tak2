#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x50]; VS1(a) virtual void Call(char*, int, int, char*, int, char*, int, float, int); };
extern "C" F32 lbl_803D5278[]; extern "C" F32 lbl_8035D998[]; extern "C" F32 lbl_8035D99C[]; extern "C" F32 lbl_8035D9A0[]; extern "C" F32 lbl_8035D9A4[];
extern "C" GP(char) lbl_80404F64;
extern "C" void fn_8023CA50(char*, int, int); extern "C" V* fn_800863A8(char*, int); extern "C" void fn_8023BDF4(char*, float);
extern "C" void fn_800E69CC(char* p) { fn_8023CA50(p, 1, 0); V* o = fn_800863A8(p + 0x2908, 0); if (o) { S16 t = (S16)(int)(lbl_803D5278[0] * lbl_8035D998[0]); float sp = lbl_8035D99C[0] / PORT_F(F32, p, 0x2ae0); if (PORT_F(S32, PORT_F(GP(char), lbl_80404F64, 0x3a0), 4) == 0x25) sp = lbl_8035D9A0[0]; if (PORT_F(S32, p, 0x2bc0)) sp = sp * PORT_F(F32, p, 0x574); o->Call(p, PORT_F(S32, p, 0x2ab8), 1, p + 0x2abc, t, p + 0x2ad4, 0, sp, 0); PORT_F(S32, p, 0x2ad4) = 0; } float r; if ((U32)PORT_F(S32, p, 0x2adc) <= 1) r = lbl_8035D9A0[0] - (PORT_F(F32, p, 0x57c) * lbl_8035D9A4[0] + lbl_8035D9A4[0]); else r = lbl_8035D9A4[0]; fn_8023BDF4(p, r); }

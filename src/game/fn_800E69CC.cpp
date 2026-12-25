#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x50]; VS1(a) virtual void Call(char*, int, int, char*, int, char*, int, float, int); };
extern "C" F32 lbl_803D5278[];
extern "C" GP(char) lbl_80404F64;
extern "C" void fn_8023CA50(char*, int, int); extern "C" V* fn_800863A8(char*, int); extern "C" void fn_8023BDF4(char*, float);
extern "C" void fn_800E69CC(char* p) { fn_8023CA50(p, 1, 0); V* o = fn_800863A8(p + 0x2908, 0); if (o) { S16 t = (S16)(int)(lbl_803D5278[0] * 300.0f); float sp = 0.7f / PORT_F(F32, p, 0x2ae0); if (PORT_F(S32, PORT_F(GP(char), lbl_80404F64, 0x3a0), 4) == 0x25) sp = 1.0f; if (PORT_F(S32, p, 0x2bc0)) sp = sp * PORT_F(F32, p, 0x574); o->Call(p, PORT_F(S32, p, 0x2ab8), 1, p + 0x2abc, t, p + 0x2ad4, 0, sp, 0); PORT_F(S32, p, 0x2ad4) = 0; } float r; if (PORT_F(U32, p, 0x2adc) <= 1) { r = PORT_F(F32, p, 0x57c) * 0.5f + 0.5f; r = 1.0f - r; } else r = 0.5f; fn_8023BDF4(p, r); }

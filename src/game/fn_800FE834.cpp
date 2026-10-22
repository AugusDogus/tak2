#include "port/types.h"
extern "C" const F32 lbl_8035EEA0[];
extern "C" const F32 lbl_8035EEA4[];
extern "C" float fn_8018CF54(float);
extern "C" void fn_800FE834(char* p, int mode, float v) { float t = v; float f; if (!(__builtin_fabsf(t) >= lbl_8035EEA0[0])) t = PORT_F(F32, p, 0x164); switch (mode) { case 0: if (PORT_F(S32, p, 0x110)) { PORT_F(S32, p, 0x10c) = 1; f = PORT_F(F32, p, 0xfc) * PORT_F(F32, p, 0xfc); PORT_F(F32, p, 0x108) = t; goto calc; } break; case 1: PORT_F(S32, p, 0x110) = mode; break; case 2: if (PORT_F(S32, p, 0x10c)) { t = PORT_F(F32, p, 0x108); PORT_F(S32, p, 0x10c) = 0; } PORT_F(S32, p, 0x110) = 0; break; } PORT_F(F32, p, 0x104) = t; f = PORT_F(F32, p, 0xfc) * PORT_F(F32, p, 0xfc); calc: { float l = fn_8018CF54(t * t + f); PORT_F(F32, p, 0x25c) = l; if (!(l >= lbl_8035EEA4[0])) PORT_F(F32, p, 0x25c) = lbl_8035EEA4[0]; } }

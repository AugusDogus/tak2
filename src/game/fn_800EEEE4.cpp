#include "port/types.h"
#include "game/vtab.h"
struct O { char pad[0x198]; VS6(a) virtual void F6(); VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS5(g) virtual void F52(); VS8(h) VS8(i) VS8(j) VS8(k) VS8(l) VS8(m) VS1(n) virtual void F102(char*); };
extern "C" F32 lbl_8035E17C[]; extern "C" F32 lbl_803D5278[];
extern "C" char lbl_8035E128[]; extern "C" char lbl_8035E138[];
extern "C" int fn_8018E650(char*, const char*, ...);
extern "C" void fn_800EEEE4(char* p) { char buf[0x48]; float t = PORT_F(F32, p, 0x14); int m = (int)(t * lbl_8035E17C[0]); int s = (int)(t - (float)(m * 60)); fn_8018E650(buf, lbl_8035E128, lbl_8035E138, m, s); PORT_F(GP(O), p, 0x18)->F102(buf); PORT_F(GP(O), p, 0x18)->F52(); PORT_F(GP(O), p, 0x18)->F6(); if (PORT_F(S32, p, 0x10)) PORT_F(F32, p, 0x14) = PORT_F(F32, p, 0x14) + lbl_803D5278[0]; }

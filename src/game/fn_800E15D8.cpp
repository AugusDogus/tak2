#include "port/types.h"
extern "C" char lbl_8035D730[]; extern "C" char lbl_8035D744[];
extern "C" F32 lbl_803D527C[]; extern "C" F32 lbl_8035D754[];
extern "C" S32 lbl_80405F88;
extern "C" void fn_800E14E4(char*, char*); extern "C" void fn_800E16F4(char*); extern "C" int Rand__RangeInt(S32*, int, int);
static inline bool Busy(char* p) { bool r = false; if (PORT_F(S32, p, 0x8c) && PORT_F(S32, p, 0x90) <= 0) r = true; return r; }
extern "C" void fn_800E15D8(char* p) { if (PORT_F(S32, p, 0x9a0) && !Busy(p)) { fn_800E14E4(p, lbl_8035D730); fn_800E16F4(p); } float now = lbl_803D527C[0]; if (now - PORT_F(F32, p, 0x9c8) < lbl_8035D754[0]) return; PORT_F(F32, p, 0x9c8) = now; int r = Rand__RangeInt(&lbl_80405F88, 0, 0x63); if (PORT_F(S32, PORT_F(GP(char), p, 0x9a8), 0x34) > r && (PORT_F(U16, PORT_F(GP(char), p, 0x80), 0xaa) & 2)) { if (!Busy(p)) { fn_800E14E4(p, lbl_8035D730); fn_800E16F4(p); } } else fn_800E14E4(p, lbl_8035D744); }

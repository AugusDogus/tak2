#include "port/types.h"
#include "math/vec.h"
extern "C" GP(char) gWorld; extern "C" S32 lbl_80405F88;
extern "C" char lbl_8035D708[]; extern "C" char lbl_8035D718[];
extern "C" int fn_8006687C(char*, Vec3f*, F32*); extern "C" int Rand__RangeInt(S32*, int, int); extern "C" void fn_800E14E4(char*, char*); extern "C" void fn_800E16F4(char*); extern "C" int CActor_StartAnimation(char*, int, int, int, int); extern "C" void fn_8020B464(char*, int, int, int);
static inline bool Busy(char* p) { bool r = false; if (PORT_F(S32, p, 0x8c) && PORT_F(S32, p, 0x90) <= 0) r = true; return r; }
extern "C" void fn_800E132C(char* p, int m, int a, int b) { int k = (U16)m; if (k == 0xf) { Vec3f v = *(Vec3f*)(p + 0x34); F32 dist; if (b != fn_8006687C(gWorld, &v, &dist)) return; int r = Rand__RangeInt(&lbl_80405F88, 0, 0x63); if (PORT_F(S32, PORT_F(GP(char), p, 0x9a8), 0x40) > r) { if (!Busy(p)) { fn_800E14E4(p, lbl_8035D708); fn_800E16F4(p); } } else fn_800E14E4(p, lbl_8035D718); } else if (k == 0xc) { CActor_StartAnimation(p, 0, 1, 0, 0); PORT_F(S32, p, 0x9a4) = 1; } else fn_8020B464(p, m, a, b); }

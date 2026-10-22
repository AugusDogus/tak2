#include "port/types.h"
#include "game/vtab.h"
struct W { VS8(a) VS6(b) virtual char* F(); };
struct R { F32 v[4]; R(const F32* o) { v[0] = o[0x18]; v[1] = o[0x1a]; v[2] = o[0x1b]; v[3] = o[0x1d]; } };
static inline bool In(const R& r, const F32* q) { return q[2] >= r.v[0] && q[0] <= r.v[2] && q[1] <= r.v[3] && q[3] >= r.v[1]; }
extern "C" void fn_80229490(char*, int);
extern "C" void fn_800AC4AC(char* p, const F32* q) { if (!PORT_F(S32, p, 0x41c)) return; R r(PORT_F(GP(F32), p, 0x80)); if (In(r, q)) fn_80229490(((W*)(p + 0x190))->F(), 4); }

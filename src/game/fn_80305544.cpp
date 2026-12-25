#include "port/types.h"
extern "C" int fn_8030531C(char*, int, int);
extern "C" void WaterPool__BuildRippleSubtree(char* p, int lvl, int idx) { char* e = PORT_F(GP(char), p, 0x144) + idx * 31; if (PORT_F(U8, e, 2) > lvl) return; int c = fn_8030531C(p, idx, 0); if (c != 0xff) WaterPool__BuildRippleSubtree(p, lvl, c); c = fn_8030531C(p, idx, 1); if (c != 0xff) WaterPool__BuildRippleSubtree(p, lvl, c); c = fn_8030531C(p, idx, 2); if (c != 0xff) WaterPool__BuildRippleSubtree(p, lvl, c); c = fn_8030531C(p, idx, 3); if (c != 0xff) WaterPool__BuildRippleSubtree(p, lvl, c); }

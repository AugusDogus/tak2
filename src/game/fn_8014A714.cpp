#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x10]; VS4(a) virtual int F(); };
struct E {
    F32 x[9]; S32 a, b;
    E() {}
    E(const E& s) { x[0] = s.x[0]; x[1] = s.x[1]; x[2] = s.x[2]; x[3] = s.x[3]; x[4] = s.x[4]; x[5] = s.x[5]; x[6] = s.x[6]; x[7] = s.x[7]; x[8] = s.x[8]; a = s.a; b = s.b; }
};
struct Table { GP(E) d; E Get(int i) { return d[i]; } };
// The entry is fetched by value and not used.
extern "C" void fn_8014A714(char* p) { int i = PORT_F(GP(V), p, 0)->F(); if (i >= 0) PORT_F(Table, p, 0x2c).Get(i); }

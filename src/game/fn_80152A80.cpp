#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; VS8(a) VS8(b) VS8(c) VS1(d) virtual int F(); };
extern "C" int fn_80152A78(char*);
extern "C" int fn_80152A80(char* p) { int r = fn_80152A78(p); return r + PORT_F(GP(V), p, 8)->F(); }

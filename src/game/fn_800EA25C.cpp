#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x10]; VS4(a) virtual int F(); };
extern "C" void fn_800EA25C(char* p, int a, int b, U16* d) { int i = PORT_F(GP(V), p, 0)->F(); if (i >= 0) PORT_F(GP(U16), p, 0x2c)[i] = d[1]; }

#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x10]; VS4(a) virtual int F(); };
struct R { F32 v[5]; };
extern "C" void fn_800E9BCC(char* p) { int i = PORT_F(GP(V), p, 0)->F(); if (i >= 0) { R r = PORT_F(GP(R), p, 0x2c)[i]; (void)r; } }

#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x10]; VS4(a) virtual int F(); };
extern "C" void fn_800E9C4C(char* p, int a, int b, F32* v) { int i = PORT_F(GP(V), p, 0)->F(); if (i < 0) return; int o = i * 0x14; PORT_F(F32, PORT_F(GP(char), p, 0x2c), o) = v[0]; PORT_F(F32, PORT_F(GP(char), p, 0x2c) + o, 4) = v[1]; PORT_F(F32, PORT_F(GP(char), p, 0x2c) + o, 8) = v[2]; PORT_F(F32, PORT_F(GP(char), p, 0x2c) + o, 0xc) = v[3]; PORT_F(F32, PORT_F(GP(char), p, 0x2c) + o, 0x10) = v[4]; }

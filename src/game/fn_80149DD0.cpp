#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x10]; VS4(a) virtual int F(); };
extern "C" char* fn_80149DD0(char* p) { int i = PORT_F(GP(V), p, 0)->F(); if (i >= 0) return PORT_F(GP(char), p, 0x2c) + i * 0x2c; return 0; }

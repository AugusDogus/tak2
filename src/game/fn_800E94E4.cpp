#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x10]; VS4(a) virtual int F(); };
extern "C" char* fn_800E94E4(char* p) { int i = PORT_F(GP(V), p, 0)->F(); if (i >= 0) return PORT_F(GP(char), p, 0x2c) + i * 0x14; return 0; }

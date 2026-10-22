#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x30]; VS8(a) VS8(b) VS1(c) virtual void F(); };
extern "C" F32 lbl_803640C4[];
extern "C" void fn_80136478(char*);
extern "C" void fn_80110104(char*, float);
extern "C" void fn_801515A8(char* p) { fn_80136478(PORT_F(GP(char), p, 0xf0)); fn_80110104(PORT_F(GP(char), p, 0), lbl_803640C4[0]); PORT_F(GP(V), p, 0)->F(); }

#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) virtual void F(float); };
extern "C" void fn_800A7F48(V* p) { p->F(PORT_F(F32, PORT_F(GP(char), p, 0x40c), 4)); }

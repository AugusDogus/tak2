#include "port/types.h"
#include "game/vtab.h"
struct O { char pad[0x198]; VS6(a) virtual void C(); VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS4(g) virtual void A(); VS1(h) virtual void B(); };
extern "C" void fn_80177F44(char* p, int f) { O* o = PORT_F(GP(O), p, 0x2c); if (o) { if (f) o->B(); else o->A(); PORT_F(GP(O), p, 0x2c)->C(); } o = PORT_F(GP(O), p, 0x30); if (o) { if (f) o->B(); else o->A(); PORT_F(GP(O), p, 0x30)->C(); } }

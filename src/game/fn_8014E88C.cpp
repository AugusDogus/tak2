#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; VS5(a) virtual void F(); virtual void G(); };
extern "C" int fn_8014E88C(char* p) { PORT_F(GP(char), p, 0xb4) = (PORT_F(S32, p, 0x5b0) && !PORT_F(S32, p, 0x5bc)) ? p + 0xb8 : p + 0x314; V* n = PORT_F(GP(V), p, 0xb4); V* c = PORT_F(GP(V), p, 0xb0); if (n != c) { c->G(); PORT_F(GP(V), p, 0xb4)->F(); PORT_F(GP(V), p, 0xb0) = PORT_F(GP(V), p, 0xb4); } return PORT_F(S32, p, 0xb0); }

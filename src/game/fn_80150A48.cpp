#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; VS5(a) virtual void F(); virtual void G(); };
extern "C" void fn_80150A48(char* p, int k) { PORT_F(GP(V), p, 0xb0)->G(); switch (k) { case 0: PORT_F(GP(char), p, 0xb4) = p + 0xb8; PORT_F(GP(char), p, 0xb0) = p + 0xb8; break; case 1: PORT_F(GP(char), p, 0xb4) = p + 0x314; PORT_F(GP(char), p, 0xb0) = p + 0x314; break; } PORT_F(GP(V), p, 0xb0)->F(); }

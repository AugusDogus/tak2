#include "port/types.h"
#include "game/vtab.h"
struct W { char pad[0x198]; virtual void D(int); };
extern "C" void fn_80177C6C(char*, int);
extern "C" void fn_801782CC(char*);
extern "C" void fn_80177BD4(char* p) { fn_80177C6C(p, 0); fn_801782CC(p); W* a = PORT_F(GP(W), p, 0x2c); if (a) { a->D(3); PORT_F(S32, p, 0x2c) = 0; } W* b = PORT_F(GP(W), p, 0x30); if (b) { b->D(3); PORT_F(S32, p, 0x30) = 0; } }

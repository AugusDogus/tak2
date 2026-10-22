#include "port/types.h"
#include "game/vtab.h"
struct B { char d[0x48]; };
struct V { char pad[4]; VS1(a) virtual void F(B*); };
struct W { char pad[4]; virtual void G(F32*); };
extern "C" void fn_8013B5D8(char* p) { B b; PORT_F(S32, &b, 4) = 0; PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x3c0)->F(&b); F32 t = PORT_F(F32, &b, 0xc); PORT_F(GP(W), PORT_F(GP(char), p, 0), 0x3c4)->G(&t); }

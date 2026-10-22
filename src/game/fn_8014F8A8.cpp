#include "port/types.h"
#include "game/vtab.h"
struct A { char pad[4]; VS1(a) virtual void Get(F32*); };
struct B { char pad[4]; virtual void Set(void*); };
struct G { char pad[0x3cc]; GP(B) b0; };
extern "C" int fn_8014F9D4(char*, S32*, S32*, char*, float, float);
extern "C" void fn_8014F8A8(char* p) { char e[16]; F32 a, b; S32 c, d, x; PORT_F(A*, PORT_F(GP(char), p, 0), 0x3c4)->Get(&a); PORT_F(A*, PORT_F(GP(char), p, 0), 0x3c8)->Get(&b); x = fn_8014F9D4(PORT_F(GP(char), p, 0) + 0x340, &c, &d, e, a, b); PORT_F(G*, p, 0)->b0->Set(&x); PORT_F(B*, PORT_F(GP(char), p, 0), 0x3d0)->Set(&c); PORT_F(B*, PORT_F(GP(char), p, 0), 0x3d4)->Set(&d); PORT_F(B*, PORT_F(GP(char), p, 0), 0x404)->Set(e); }

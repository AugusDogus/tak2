#include "port/types.h"
#include "game/vtab.h"
struct A { S32 a; S32 b; char r[0xc]; };
struct V { char pad[4]; VS1(x) virtual void F(A*); };
extern "C" GP(char) lbl_80404F64;
extern "C" void fn_80135FC0(char*);
extern "C" void fn_8015A7E0(char*, char*);   // out a2=13: harness only. It READS a V3 from the buffer, which nothing fills, in the original too (uninitialised stack; UB in the original)
extern "C" void fn_8015A42C(char*, float);
extern "C" void fn_8015A844(char*);
extern "C" void fn_8015966C(char* p, float t) { fn_80135FC0(PORT_F(GP(char), p, 0xf0)); S32 v = PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x2824); if (v) { A x; char buf[0x34]; x.b = 0; PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x3c0)->F(&x); fn_8015A7E0(p, buf); if (PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x282c) == PORT_F(S32, lbl_80404F64, 0x38ec) && PORT_F(S32, p, 0x1bc)) fn_8015A42C(p, t); } else fn_8015A844(p); PORT_F(S32, p, 0x1bc) = v; }

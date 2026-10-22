#include "port/types.h"
#include "game/vtab.h"
struct B { S32 a; S32 b; char c[4]; F32 h; char d[8]; F32 f; char e[6]; U8 k; char g[0x25]; B() { b = 0; } };
struct V1 { char pad[4]; VS1(a) virtual void F(B*); };
struct V0 { char pad[4]; virtual void G(S32*); };
extern "C" F32 lbl_80361A1C[];
extern "C" void fn_8013B4F4(char* p) { B b; PORT_F(GP(V1), PORT_F(GP(char), p, 0), 0x3c0)->F(&b); S32 r = 0; if (b.k != 0xff && !(b.f < lbl_80361A1C[0])) { float y = PORT_F(F32, PORT_F(GP(char), p, 0), 0x38) + PORT_F(F32, p, 0x28d8); char* c = PORT_F(GP(char), p, 0x128); if (!(y >= b.h + PORT_F(F32, c, 0x18)) && !(y <= b.h - PORT_F(F32, c, 0x1c))) r = 1; } PORT_F(GP(V0), PORT_F(GP(char), p, 0), 0x3bc)->G(&r); }

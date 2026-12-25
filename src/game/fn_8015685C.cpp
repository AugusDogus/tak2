#include "port/types.h"
#include "game/vtab.h"
struct B { F32 a, b; char r[0x10]; };
struct V { char pad[4]; VS1(x) virtual void F(B*); };
extern "C" F32 lbl_80364454[];
extern "C" void fn_80151F18(char*);
extern "C" void fn_8015685C(char* p) { float a = PORT_F(F32, p, 0x124); if (a > PORT_F(F32, p, 0x144)) a = PORT_F(F32, p, 0x144); B b; PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x3ec)->F(&b); float s = PORT_F(F32, p, 0x154); a = b.a * a - (lbl_80364454[0] - b.a) * PORT_F(F32, PORT_F(GP(char), p, 0), 0x2d4) * s; float g = PORT_F(F32, p, 0x168) * (b.b - PORT_F(F32, p, 0x16c)) + PORT_F(F32, p, 0x14c); if (g > a) a = g; char* q = PORT_F(GP(char), p, 0xf0); PORT_F(F32, q, 0x6cc) = a; PORT_F(F32, q, 0x6d0) = s;  fn_80151F18(PORT_F(GP(char), p, 0xf0)); }

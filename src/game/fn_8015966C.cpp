#include "port/types.h"
#include "game/vtab.h"
struct V3 { F32 x, y, z; };
// path query result, filled in by the virtual call: +0x14 is the target position
struct A { S32 a; S32 b; S32 r[3]; V3 pos; S32 s[9]; A() { b = 0; } };
struct V { char pad[4]; VS1(x) virtual void F(A*); };
extern "C" GP(char) lbl_80404F64;
extern "C" void fn_80135FC0(char*);
extern "C" void fn_8015A7E0(char*, V3*);
extern "C" void fn_8015A42C(char*, float);
extern "C" void fn_8015A844(char*);
extern "C" void fn_8015966C(char* p, float t) {
    fn_80135FC0(PORT_F(GP(char), p, 0xf0));
    S32 v = PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x2824);
    if (v) {
        A x;
        PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x3c0)->F(&x);
        fn_8015A7E0(p, &x.pos);
        if (PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x282c) == PORT_F(S32, lbl_80404F64, 0x38ec) && PORT_F(S32, p, 0x1bc))
            fn_8015A42C(p, t);
    } else
        fn_8015A844(p);
    PORT_F(S32, p, 0x1bc) = v;
}

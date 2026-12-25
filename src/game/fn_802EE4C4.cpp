#include "port/types.h"
inline void* operator new(unsigned, void* p) { return p; }
extern "C" { extern const F32 lbl_8038A264[]; extern const F32 lbl_8038A268[]; extern const F32 lbl_8038A26C[]; void fn_802EEB94(void* o, float a, float b, float c); }
struct E { char c[4]; E() {} };
struct S { S32 a, b, c, d; S() {
 b = 0;
 a = 0;
 c = 0;
 d = 0;
 } };
struct S2 { S32 a, b, c, d; S2() {
 b = 0;
 a = 0;
 c = 0;
 d = 0;
 } };
struct O {
    S s0; S32 c10; E e[8]; char pad[0x234 - 0x34]; S32 c234; S2 s1; char gap[0xc]; S2 s2;
    O() {
        float a = lbl_8038A264[0];
        float b = lbl_8038A268[0];
        float c = lbl_8038A26C[0];
        c10 = 0;
        c234 = 0;
        fn_802EEB94(this, a, b, c);
    }
};
extern "C" O* LeafSystem__Construct(void* p) { return new (p) O; }

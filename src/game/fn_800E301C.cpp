// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern const U8 lbl_80406467;            // default wheel flag
void fn_800E62BC(char* o);
void fn_800EA674(char*);
}
struct Obj {
    char pad[0x30];
    VS8(a) VS8(b) VS1(c)
    virtual void V17();
    VS2(d)
    virtual void V20();
};
// Reset a vehicle-like object (o) to its start: velocities zeroed, position and orientation restored from
// +0x28c8 / +0x28d4, two refresh virtuals, the six floats at +0x578 zeroed; each of its 2 x 2 wheels (0x8ac bytes,
// first at +0x5cc, 0x1160 per pair) gets its contact state cleared (100 history slots, default flag, rest length
// +0x9c from +0x34 and force +0xa0) and is re-initialised; then fn_800E62BC and the driving state is cleared.
extern "C" void fn_800E301C(char* o)
{
    F(F32, o, 0x64) = 0.0f; F(F32, o, 0x6c) = 0.0f; F(F32, o, 0x68) = 0.0f;
    F(F32, o, 0x70) = 0.0f; F(F32, o, 0x78) = 0.0f; F(F32, o, 0x74) = 0.0f;
    U32 x = F(U32, o, 0x28c8), z = F(U32, o, 0x28d0), y = F(U32, o, 0x28cc);
    F(U32, o, 0x34) = x; F(U32, o, 0x3c) = z; F(U32, o, 0x38) = y;
    for (int i = 0; i < 9; i++) F(F32, o, 0x40 + i * 4) = F(F32, o, 0x28d4 + i * 4);
    ((Obj*)o)->V20();
    ((Obj*)o)->V17();
    for (int i = 0; i < 6; i++) F(F32, o, 0x578 + i * 4) = 0.0f;
    volatile float zero = 0.0f;
    for (int a = 0; a <= 1; a++) {
        for (int b = 0; b <= 1; b++) {
            char* w = o + a * 0x1160 + b * 0x8ac + 0x5cc;
            F(F32, w, 0x94) = 0.0f;
            F(F32, w, 0x98) = 0.0f;
            F(S32, w, 0x15c) = 0;
            F(S32, w, 0xbc) = 0;
            F(U8, w, 0x44) = lbl_80406467;
            F(S32, w, 0xc0) = 0;
            F(S32, w, 0xc4) = 0;
            F(S32, w, 0xc8) = 0;
            F(S32, w, 0x23c) = 0;
            for (int k = 0; k < 100; k++) F(S32, w, 0x87c - k * 0x10) = 0;
            F(S32, w, 0x880) = -1;
            float zz = zero;
            float rest = zz * F(F32, w, 0x38) + F(F32, w, 0x34);
            F(F32, w, 0x9c) = rest;
            F(F32, w, 0xa0) = F(F32, w, 0x3c) * rest;
            fn_800EA674(w);
        }
    }
    fn_800E62BC(o);
    F(S32, o, 0x2bb8) = 0;
    F(F32, o, 0x414) = 1.0f;
    F(F32, o, 0x2b50) = 0.0f;
    F(S32, o, 0x41c) = 0;
    F(S32, o, 0x408) = 0;
    F(S32, o, 0x40c) = 0;
    F(F32, o, 0x410) = 1.0f;
    F(S32, o, 0x418) = 0;
    F(F32, o, 0x2b44) = 0.0f;
    F(S32, o, 0x2b48) = 0;
    F(F32, o, 0x2b4c) = 0.0f;
    F(S32, o, 0x2b54) = 0;
}

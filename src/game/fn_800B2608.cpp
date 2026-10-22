// ppcdiff-run: --sane PPC_RET=fn_801BB95C=0x92000000
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_801BB95C=0x92000000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
void fn_80092B50(char*, char*);           // base object constructor (type id)
void* memset(void*, int, unsigned int);
extern char lbl_803C5E8C[];               // creature type id
extern char lbl_80368930[], lbl_80368888[], lbl_80368868[], lbl_80368798[];   // vtables of the creature class and its bases
extern const float lbl_8035BAFC[];        // 0
}
struct PtrArray { GP(GP(char)) data; S32 count, cap, grow, clearOnFree, f14; };
// Equivalent: constructor of the creature class (vtables of the four bases, the member array at +0x7c8 with 8 slots,
// two 5-element member arrays with empty constructors, the state fields zeroed). The original's two empty 5-count
// loops come from the member array constructors.
extern "C" char* fn_800B2608(char* o)
{
    fn_80092B50(o, lbl_803C5E8C);
    F(GP(char), o, 0x190) = lbl_80368888;
    F(GP(char), o, 0x1ac) = lbl_80368868;
    F(GP(char), o, 0x4ac) = lbl_80368798;
    F(GP(char), o, 0x30) = lbl_80368930;
    PtrArray* a = (PtrArray*)(o + 0x7c8);
    a->data = (GP(char)*)new char[0x20];
    a->f14 = 0;
    a->grow = 8;
    a->count = 0;
    a->cap = 8;
    a->clearOnFree = 0;
    F(S32, o, 0xac8) = 0;
    F(S32, o, 0x8e8) = 0;
    F(S32, o, 0x8ec) = 0;
    F(S32, o, 0xa7c) = 0;
    F(S32, o, 0xa78) = 0;
    F(S32, o, 0xacc) = 0;
    F(S32, o, 0xad0) = 0;
    F(Vec3f, o, 0xa9c) = Vec3f(lbl_8035BAFC[0], lbl_8035BAFC[0], lbl_8035BAFC[0]);
    memset(o + 0xa38, 0, 0x40);
    memset(o + 0x7ec, 0, 0x32);
    memset(o + 0x8a8, 0, 0x32);
    F(F32, o, 0xa2c) = lbl_8035BAFC[0];
    F(S32, o, 0xa1c) = 0;
    F(S32, o, 0x820) = 0;
    F(S32, o, 0x904) = 0;
    return o;
}

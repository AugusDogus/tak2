#include "port/types.h"
extern "C" char lbl_8036BE68[];
extern "C" char lbl_8036D610[];
extern "C" char lbl_8036BF48[];
extern "C" char lbl_8036BF28[];
extern "C" char lbl_8036BF08[];
extern "C" char lbl_8036BEE8[];
struct State;
typedef void (State::*Method)();
// signal connection: base part (link, vtable) and an empty target; the four classes differ only in their vtable
struct SlotBase {
    S32 link;
    GP(char) vt;
    SlotBase() { vt = lbl_8036D610; link = 0; }
};
struct Slot : SlotBase {
    GP(State) owner;
    Method fn;
    S32 f14;
};
struct SlotA : Slot { SlotA() { vt = lbl_8036BF48; owner = 0; fn = 0; } };
struct SlotB : Slot { SlotB() { vt = lbl_8036BF28; owner = 0; fn = 0; } };
struct SlotC : Slot { SlotC() { vt = lbl_8036BF08; owner = 0; fn = 0; } };
struct SlotD : Slot { SlotD() { vt = lbl_8036BEE8; owner = 0; fn = 0; } };
inline void* operator new(unsigned, void* p) { return p; }
struct State {
    S32 avatar;
    GP(char) vt;
    char p8[0xb0];
    char walk[0x25c];
    char ride[0x1e4];
    char slotA[0x18], slotB[0x18], slotC[0x18], slotD[0x18];
    char p558[8];
    S32 f560;
    char p564[0x7c];
    S32 f5e0;
    char p5e4[0x10];
    S32 f5f4;
};
extern "C" int fn_8014A984(char*, int, State*);
extern "C" int fn_801238AC(char*, int, State*);
extern "C" State* fn_8014C13C(State* p, int a)
{
    p->avatar = a;
    p->vt = lbl_8036BE68;
    fn_8014A984(p->walk, a, p);
    fn_801238AC(p->ride, a, p);
    new (p->slotA) SlotA;
    new (p->slotB) SlotB;
    new (p->slotC) SlotC;
    new (p->slotD) SlotD;
    p->f560 = 3;
    p->f5e0 = 0;
    p->f5f4 = 0;
    return p;
}

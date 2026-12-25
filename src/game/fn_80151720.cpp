#include "port/types.h"
extern "C" char lbl_8036C2C8[];
extern "C" char lbl_8036D610[];
extern "C" char lbl_8036C350[];
struct State;
typedef void (State::*Method)();
// signal connection: base part (link, vtable) and an empty target
struct SlotBase {
    S32 link;
    GP(char) vt;
    SlotBase() { vt = lbl_8036D610; link = 0; }
};
struct Slot : SlotBase {
    GP(State) owner;
    Method fn;
    Slot() { vt = lbl_8036C350; owner = 0; fn = 0; }
};
inline void* operator new(unsigned, void* p) { return p; }
struct State {
    S32 avatar;
    GP(char) vt;
    char p8[8];
    char s10[0x1ac];
    char s1bc[0x198];
    char s354[0x170];
    char s4c4[0x22c];
    char slot[0x14];
};
extern "C" char* fn_8011E7A4(char*, int, State*);
extern "C" char* fn_80156ED8(char*, int, State*);
extern "C" char* fn_80156274(char*, int, State*);
extern "C" char* fn_8017B40C(char*, int, State*);
extern "C" State* fn_80151720(State* p, int a)
{
    p->avatar = a;
    p->vt = lbl_8036C2C8;
    fn_8011E7A4(p->s10, a, p);
    fn_80156ED8(p->s1bc, a, p);
    fn_80156274(p->s354, a, p);
    fn_8017B40C(p->s4c4, a, p);
    new (p->slot) Slot;
    return p;
}

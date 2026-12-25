// ppcdiff-run: --sane PPC_POKE=a1+0x898=1
// ppcdiff-run: --sane PPC_POKE=a1+0x898=0,a1+0x928=5
// ppcdiff-run: --sane PPC_POKE=a1+0x898=0,a1+0x928=1 PPC_RET=fn_8002F420=0
// ppcdiff-run: --sane PPC_POKE=a1+0x898=0,a1+0x928=0x10,a1+0x824=0 PPC_RET=fn_8002F420=1
// ppcdiff-run: --sane PPC_POKE=a1+0x898=0,a1+0x928=0x11,a1+0x824=1,a2+0x1c=0x32 PPC_RET=fn_8002F420=1,fn_800B6218=1
// ppcdiff-run: --sane PPC_POKE=a1+0x898=0,a1+0x928=0x19,a1+0x824=1,a2+0x1c=0x32 PPC_RET=fn_8002F420=1,fn_800B6218=0
// ppcdiff-run: --sane PPC_POKE=a1+0x898=0,a1+0x928=0x19,a1+0x824=1,a2+0x1c=0x32,a1+0x94c=0 PPC_RET=fn_8002F420=1,fn_800B6218=0
// ppcdiff-run: --sane PPC_POKE=a1+0x898=0,a1+0x928=1,a1+0x824=1,a2+0x1c=0x31 PPC_RET=fn_8002F420=1
#include "port/types.h"
#include "math/vec.h"
struct Request { Vec3f pos; char padc[0x10]; S32 kind; S32 result; };
struct HitRecord { S32 m0; S32 type; S32 m8, mc, m10; S32 strength; S32 kind; Vec3f pos; };
struct Creature {
    char pad0[0x824]; S32 stance; char pad828[8]; F32 health;      // +0x830
    char pad834[0x898 - 0x834]; S32 carried;
    char pad89c[0x928 - 0x89c]; S32 state;
    char pad92c[0x94c - 0x92c]; GP(void) rider;
    char pad950[0xa38 - 0x950]; HitRecord hit;
    int State() { return state; }
    void SetHit(Request* r, int type, int strength) {
        hit.pos = r->pos;
        hit.kind = r->kind;
        hit.type = type;
        hit.strength = strength;
        hit.m8 = 0;
        hit.mc = 0;
        hit.m0 = 0;
    }
};
extern "C" {
int fn_8002F420(Request*, Creature*);    // object matches the find request
void fn_800B607C(Creature*);             // drop the carried thing
int fn_800B6218(Creature*);
void fn_800B65C8(Creature*, int);        // set state
void fn_802A1494(void*);
}
// Area-damage hit on the creature from a request (kind +0x1c, result +0x20): ignored while carried, dead (states
// 5 / 6), outside the request, or stunned (states 0x10 / 0x11) in stance 0. The hit record is filled as a hazard hit
// (strength 2 for kind 0x32, else 4 with the health cleared) and the creature goes to state 4; a kind-0x32 hit also
// drops what it carries and detaches its rider in state 0x19. Returns 1.
// The second test of each pair goes through an inline so that g++ does not fold the adjacent equalities into a range check.
extern "C" int fn_800B7A94(Creature* s, Request* req)
{
    if (s->carried != 0) return 1;
    if (s->state == 5 || s->State() == 6) return 1;
    if (fn_8002F420(req, s) == 0) return 1;
    if (s->stance == 0 && (s->state == 0x10 || s->State() == 0x11)) return 1;
    req->result = 0;
    if (req->kind == 0x32) {
        s->SetHit(req, 1, 2);
        if (fn_800B6218(s) != 0) fn_800B607C(s);
        if (s->state == 0x19 && s->rider != 0) fn_802A1494(s->rider);
        fn_800B65C8(s, 4);
        return 1;
    } else {
        s->health = 0.0f;
        s->SetHit(req, 1, 4);
        fn_800B65C8(s, 4);
        return 1;
    }
}

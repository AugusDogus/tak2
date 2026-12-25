// ppcdiff-run: --sane PPC_ARGS=f1=0.0
// ppcdiff-run: --sane PPC_ARGS=a2=1,f1=0.5 PPC_POKE=a1+0x1b8=1 PPC_RET=fn_80190C20=1
// ppcdiff-run: --sane PPC_ARGS=a2=1,f1=0.5 PPC_POKE=a1+0x1b8=2,a1+0x24=0x40000000 PPC_RET=fn_80190C20=0
// ppcdiff-run: --sane PPC_ARGS=a2=1,f1=0.5 PPC_POKE=a1+0x1b8=2,a1+0x24=0x3e000000 PPC_RET=fn_80190C20=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=2,f1=0.5 PPC_POKE=0x920001b8=0,0x920001a4=0x92100000,0x921001a0=0x10 PPC_RET=fn_80190C20=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=2,f1=0.5 PPC_POKE=0x920001b8=0,0x920001a4=0x92100000,0x921001a0=0x20 PPC_RET=fn_80190C20=0
// ppcdiff-run: --sane PPC_ARGS=a2=3 PPC_POKE=a1+0x1b8=0 PPC_CMPVALS=1
#include "port/types.h"
#include "math/vec.h"
struct Rec { U32 flags; char pad4[0x36]; char sound[0x64]; char effect[0x32]; };
struct Slot { F32 amount; U32 flags; S32 x; };
struct Actor { char pad[0x34]; Vec3f pos; };
struct Inv {
    char pad0[4]; S32 pending; char pad8[8]; F32 m10, m14;
    Slot slots[33];
    GP(Rec) recs; char pad1a8[0x10]; S32 cur; char pad1bc[0x60]; GP(Actor) owner;
};
extern "C" {
int fn_8011C2E0(Inv* p, int id, U32 mask, int keep);
int fn_80190C20(const char*, const char*);   // strcmp
void fn_801C0BA4(const char*, Actor*, void*);   // sound on an object
void fn_8028D774(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);   // spawn effect
}
// Uses up `amount` of inventory item `idx` (o: item table +0x1a4 with 0xd0-byte records - flags +0, use sound
// +0x3a, use effect +0x9e -, owner +0x21c, per-item amount / flags at +0x18 + idx * 0xc, current item +0x1b8):
// plays the item's sound and effect when named; the current item is switched away (fn_8011C2E0) with +0x14
// cleared; otherwise the amount drops (not below 0), the flag bits `mask` are cleared and an item with table flag
// 0x10 becomes the pending one (+4) with a 3 s delay (+0x10).
extern "C" void fn_8011BC54(Inv* o, int idx, U32 mask, float amount)
{
    if (amount == 0.0f) return;
    if (fn_80190C20(o->recs[idx].sound, "") != 0)
        fn_801C0BA4(o->recs[idx].sound, o->owner, 0);
    if (fn_80190C20(o->recs[idx].effect, "") != 0)
        fn_8028D774(o->recs[idx].effect, &o->owner->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    if (idx == o->cur) {
        fn_8011C2E0(o, 0, 0, 1);
        o->m14 = 0.0f;
        return;
    }
    if (!(o->slots[idx].amount >= amount)) o->slots[idx].amount = 0.0f;
    else o->slots[idx].amount -= amount;
    o->slots[idx].flags &= ~mask;
    if (o->recs[idx].flags & 0x10) {
        o->pending = idx;
        o->m10 = 3.0f;
    }
}

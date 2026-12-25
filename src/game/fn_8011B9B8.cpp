#include "port/types.h"
#include "math/vec.h"
struct Rec { U32 flags; char pad4[4]; char pickSound[0x64]; char pickEffect[0x64]; };
struct Slot { F32 amount; U32 flags; F32 max; };
struct Actor { char pad[0x34]; Vec3f pos; char p40[0x1e4]; F32 f224; };
struct Inv {
    char pad0[4]; S32 pending; char pad8[8]; F32 m10, m14;
    Slot slots[33];
    GP(Rec) recs; char pad1a8[0x10]; S32 cur; char pad1bc[0x54]; S32 hint210, hint214; char p218[4]; GP(Actor) owner;
    bool Full(int i) { return (recs[i].flags & 0x2000) && slots[i].amount >= slots[i].max; }
};
struct Progress { char p0[4]; S32 level; };
struct Game { char p0[0x3a0]; GP(Progress) prog; };
extern "C" {
extern GP(Game) gWorld;               // game globals
int fn_8006D5D8(Game*, const char*, int);      // show a hint
int fn_8011B814(Inv*, int, U32);
int fn_8011C2E0(Inv* p, int id, U32 mask, int keep);
int strcasecmp(const char*, const char*);   // strcmp
int fn_801C0BA4(const char*, Actor*, void*);   // sound on an object
int ParticleEffect_Spawn(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);   // spawn effect
}
// Gives `amount` of item `item` to the player's item state (w; definitions w+0x1a4, 0xd0 bytes each: flags, sound
// +8, effect +0x6c; per-item slots of 0xc bytes at w+0x18: amount, flags, maximum; player w+0x21c). A capped item
// (definition flag 0x2000) that is already full returns 0. Otherwise the pickup sound and effect play, the amount
// is added (and capped), the first pickup of items 15..17 / 18 shows its hint outside level 0, `flags` are added
// to the slot, and by definition flags the item is shown (0x10), selected / started (0x200 with 0x100 / 1) and
// the HUD kept up for 5 seconds (0x400). Returns 1.
extern "C" int fn_8011B9B8(Inv* w, int item, U32 flags, float amount)
{
    if ((w->recs[item].flags & 0x2000) && w->slots[item].amount >= w->slots[item].max) return 0;
    if (strcasecmp(w->recs[item].pickSound, "") != 0)
        fn_801C0BA4(w->recs[item].pickSound, w->owner, 0);
    if (strcasecmp(w->recs[item].pickEffect, "") != 0)
        ParticleEffect_Spawn(w->recs[item].pickEffect, &w->owner->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    w->slots[item].amount += amount;
    switch ((U32)item) {
    case 15:
    case 16:
    case 17:
        if (!w->hint210 && gWorld->prog->level > 0) {
            w->hint210 = 1;
            fn_8006D5D8(gWorld, "JIB_1060", 2);
        }
        break;
    case 18:
        if (!w->hint214 && gWorld->prog->level > 0) {
            w->hint214 = 1;
            fn_8006D5D8(gWorld, "DY2_570", 2);
        }
        break;
    }
    if ((w->recs[item].flags & 0x2000) && w->slots[item].amount >= w->slots[item].max)
        w->slots[item].amount = w->slots[item].max;
    w->slots[item].flags |= flags;
    if (w->recs[item].flags & 0x10) {
        w->pending = item;
        w->m10 = 3.0f;
    }
    if (w->recs[item].flags & 0x200) {
        if (w->recs[item].flags & 0x100) fn_8011C2E0(w, item, flags, 0);
        if (w->recs[item].flags & 1) fn_8011B814(w, item, flags);
    }
    if (w->recs[item].flags & 0x400) {
        w->m14 = 5.0f;
        w->owner->f224 = 5.0f;
    }
    return 1;
}

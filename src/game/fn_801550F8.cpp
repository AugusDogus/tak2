#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Item { char p0[0x4f0]; S32 id; };
struct Weapon {
    char p0[0x1b8];
    S32 cur;                             // +0x1b8: active item
    char p1bc[0x4c];
    S32 locked;                          // +0x208
    int Active() { return cur != 0; }
};
struct GroundRec { S32 kind; };
struct Ground { char pad[4]; VS1(a) virtual void Probe(GroundRec* rec); };
struct Body { char p0[0x282c]; S32 surface; };
struct Actor {
    char p0[0x34];
    Vec3f pos;                           // +0x34
    char p40[0x1e8];
    S32 used;                            // +0x228
    char p22c[0xc8];
    F32 cost;                            // +0x2f4
    char p2f8[0x34];
    S32 state;                           // +0x32c
    GP(void) pad;                        // +0x330
    char p334[0x88];
    GP(Ground) ground;                   // +0x3bc
    char p3c0[0x78];
    GP(Body) body;                       // +0x438
    char p43c[0x57bc];
    GP(Weapon) weapon;                   // +0x5bf8
    char p5bfc[0x8e0];
    GP(Item) item;                       // +0x64dc
};
struct Game { char p0[0x3a0]; GP(S32) world; char p3a4[0x3548]; S32 surface; };
struct Level { U32 flags; char p4[0x30]; };
struct LevelTable { char p0[0x20]; Level rows[1]; };
struct Clock { char p0[0x1c]; F32 dt; F32 time; F32 real; };
struct ItemUse {
    GP(void) rail;
    S32 f4;
    GP(Actor) pl;
    S32 active;                          // +0xc
};
extern "C" {
extern GP(Game) gWorld;
extern LevelTable gLevels;          // level table (0x34 bytes per level, flags at +0x20)
extern Clock gTime;
void fn_80086FA8(Item*, Actor*);
void fn_8010F2C8(Actor*, float, float, float, Vec3f*);
void fn_8010F7AC(Actor*, int);
int fn_80119C38(void*, int);             // button pressed
int fn_8011B0F8(Weapon*, int, float);
int fn_8011B9B8(Weapon*, int, int, float);
void fn_8011BC54(Weapon*, int, int, float);       // end an item/weapon mode
int fn_80154CB8(ItemUse* s);
int fn_801550A4(Actor*);
void fn_801553CC(ItemUse*);
float fn_80182684(Weapon*, int);
}
static inline bool HasPower(Actor* p, float cost) { return fn_80182684(p->weapon, 0x14) >= cost; }
// Item-use tick of a player component (s; player s+8, item state player+0x5bf8 with the active item at +0x1b8).
// Button 5 starts the pending item (s+0xc) or, in levels without flag 0x80, ends the active one; an active item also
// ends when fn_80154CB8 refuses it, on the special ground of level surface globals+0x38ec in state 0xb, or when its
// charge (fn_80182684(.., 0x14)) falls below player+0x2f4 * rate, otherwise it drains. Leaving item 10 re-enables
// the player. player+0x228 is set when the button was consumed.
extern "C" void fn_801550F8(ItemUse* s, float rate)
{
    int prev = s->pl->used;
    s->pl->used = 0;
    int used = 0;
    fn_801553CC(s);
    if (!fn_801550A4(s->pl)) return;
    int old = s->pl->weapon->cur;
    if (!prev && s->active && fn_80119C38(s->pl->pad, 5)) {
        used = 1;
        fn_80086FA8(s->pl->item, s->pl);
        fn_8011B9B8(s->pl->weapon, s->pl->item->id, 0, 1.0f);
    }
    int cur = s->pl->weapon->cur;
    if (s->pl->weapon->Active()) {
        if (!prev && !used && fn_80119C38(s->pl->pad, 5) && !(gLevels.rows[gWorld->world[1]].flags & 0x80)) {
            fn_8011BC54(s->pl->weapon, cur, 0, 1.0f);
            used = 1;
        }
        if (!fn_80154CB8(s)) fn_8011BC54(s->pl->weapon, cur, 0, 1.0f);
        GroundRec rec;
        s->pl->ground->Probe(&rec);
        if (cur != 9 && rec.kind && s->pl->state == 0xb && s->pl->body->surface == gWorld->surface)
            fn_8011BC54(s->pl->weapon, cur, 0, 1.0f);
        if (s->pl->weapon->locked != cur) {
            if (HasPower(s->pl, s->pl->cost * rate))
                fn_8011B0F8(s->pl->weapon, 1, s->pl->cost * gTime.dt * rate);
            else
                fn_8011BC54(s->pl->weapon, cur, 0, 1.0f);
        }
    }
    if (old == 0xa && s->pl->weapon->cur != 0xa) {
        fn_8010F7AC(s->pl, 0);
        fn_8010F2C8(s->pl, -1.0f, 100.0f, 1000.0f, &s->pl->pos);
    }
    if (used) s->pl->used = 1;
}

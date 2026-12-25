#include "port/types.h"
struct Vec3f { F32 x, y, z; };
struct Clock { char pad[0x1c]; F32 dt; F32 time; };
struct TypeId { S32 value, mask; };
struct Actor { S32 type; char pad4[0x1f8]; S32 state; };
struct Model { char pad[0xc]; GP(void) nodes; char pad10[0xf4]; U32 flags; };
struct Inv;
struct Player {
    char pad[0x80]; GP(Model) model; char pad84[0x18c]; S32 m210; char pad214[0xe8]; F32 cost; F32 m300; char pad304[8]; F32 m30c, m310; char pad314[4]; F32 m318;
    char pad31c[0x58dc]; GP(Inv) inv; char pad5bfc[0x768]; GP(Actor) held; char pad6368[0x1bc]; S32 m6524;
    char pad6528[0x22c]; F32 charge;
};
struct Mount { char pad[0x2824]; S32 on; };
struct Ability { GP(Player) pl; char pad4[0xec]; GP(Mount) mount; char padf4[0x22c]; S32 m320; };
extern "C" {
extern TypeId kClass_Enemy[];               // class id / mask
extern Clock gTime;                  // game clock
int fn_8010F17C(Player*);                   // component active
int fn_801152A8(Player*);                   // current stance
int CAvatar_StartAnimation(Player*, int, int, int, int, int);  // start a move
int fn_8011A730(Inv*);
int fn_8011B0F8(Inv*, int, float);          // drain the item meter
int fn_8011B814(Inv*, int, int);
int fn_8011B9B8(Inv*, int, int, float);     // give an item
void fn_8012D804(Ability*, int);            // change stance
float fn_80182684(Inv*, int);
int ts_GetCurrentScript(Model*, int);               // current animation id
void fn_802ABF14(Model*, int, int);         // set animation id of a channel
}
static inline bool IsType(Actor* o, TypeId* t) { return (o->type & t->mask) == t->value; }
static inline bool HasPower(Player* p, float cost) { return fn_80182684(p->inv, 0x14) >= cost; }
// Attack button on the burning ground (s; *s = player): only in a normal, controllable state outside the on-fire and
// knock-down animations. Holding object kind 0x30 of class kClass_Enemy the player throws it (move 0x500);
// otherwise item 5 is given and started, the burn timer cleared, and the attack 0x4400/0x4401 (or, with s+0x320
// set, 0x4100/0x4101) starts in its plain or charged form.
extern "C" void fn_8012D26C(Ability* s)
{
    int a = (S16)ts_GetCurrentScript(s->pl->model, 0);
    ts_GetCurrentScript(s->pl->model, 1);
    if (s->pl->m210 > 2) return;
    if (!fn_8010F17C(s->pl)) return;
    if (fn_801152A8(s->pl)) return;
    if (a == 0x5600 || a == 0x5601 || a == 0x5602 || a == 0x5603 || a == 0x5c00 || a == 0x6a00 || a == 0x3700) return;
    if (s->pl->held && IsType(s->pl->held, kClass_Enemy) && s->pl->held->state == 0x30) {
        CAvatar_StartAnimation(s->pl, 0x500, 0, 1, 1, 1);
        return;
    }
    fn_8011B9B8(s->pl->inv, 5, 0, 1.0f);
    fn_8011B814(s->pl->inv, 5, 0);
    s->pl->charge = 0.0f;
    if (!s->m320) {
        if (s->pl->m6524 > 1 && fn_8011A730(s->pl->inv) && HasPower(s->pl, s->pl->m30c)) {
            s->pl->model->flags |= 0x40000;
            fn_8011B0F8(s->pl->inv, 0, s->pl->m30c);
            CAvatar_StartAnimation(s->pl, 0x4401, 0, 1, 0, 1);
        } else {
            s->pl->model->flags &= ~0x40000;
            CAvatar_StartAnimation(s->pl, 0x4400, 0, 1, 0, 1);
        }
    } else {
        if (s->pl->m6524 > 2 && fn_8011A730(s->pl->inv) && HasPower(s->pl, s->pl->m300)) {
            s->pl->model->flags |= 0x40000;
            fn_8011B0F8(s->pl->inv, 0, s->pl->m300);
            CAvatar_StartAnimation(s->pl, 0x4101, 0, 1, 0, 1);
        } else {
            s->pl->model->flags &= ~0x40000;
            CAvatar_StartAnimation(s->pl, 0x4100, 0, 1, 0, 1);
        }
    }
}

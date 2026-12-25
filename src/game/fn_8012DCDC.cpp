#include "port/types.h"
struct Vec3f { F32 x, y, z; };
struct Clock { char pad[0x1c]; F32 dt; F32 time; };
struct TypeId { S32 value, mask; };
struct Actor { S32 type; char pad4[0x1f8]; S32 state; };
struct Model { char pad[0xc]; GP(void) nodes; char pad10[0xf4]; U32 flags; };
struct Inv;
struct Player {
    char pad[0x80]; GP(Model) model; char pad84[0x18c]; S32 m210; char pad214[0xe8]; F32 cost; char pad300[0x18]; F32 m318;
    char pad31c[0x58dc]; GP(Inv) inv; char pad5bfc[0x768]; GP(Actor) held; char pad6368[0x1bc]; S32 m6524;
    char pad6528[0x22c]; F32 charge;
};
struct Mount { char pad[0x2824]; S32 on; };
struct Ability { GP(Player) pl; char pad4[0xec]; GP(Mount) mount; char padf4[0x234]; F32 next; };
extern "C" {
extern TypeId kClass_Enemy[];               // class id / mask
extern Clock gTime;                  // game clock
int fn_8010F17C(Player*);                   // component active
void CActor_SetAnimScriptVarInt(Player*, const char*, void*, int);   // set an animation input
int fn_801152A8(Player*);                   // current stance
void fn_80115318(Player*, int);             // set stance
int CAvatar_StartAnimation(Player*, int, int, int, int, int);  // start a move
void fn_80119780(Player*, int);
int fn_80119790(Player*, int);
int fn_8011A730(Inv*);
int fn_8011B0F8(Inv*, int, float);
void fn_8012D804(Ability*, int);            // change stance
float fn_80182684(Inv*, int);
int ts_GetCurrentScript(Model*, int);               // current animation id
void* AvatarGetScriptVarInt(Player*, const char*, int);   // animation input
int fn_8011551C(Player*);                    // hand node
void* fn_80286054(const char*, Player*, void*, float, float);   // attached effect
int fn_80287308(void*);
void fn_802ABF14(Model*, int, int);          // set animation id of a channel
void* Skeleton__GetBoneById(void*, int);
}
static inline bool IsType(Actor* o, TypeId* t) { return (o->type & t->mask) == t->value; }

// Charge update of a player component (s; *s = player): the charge time +0x6754 advances by the frame time. Unless
// a request is pending: the stance is cleared when the player state +0x210 > 2, nothing is charged (+0x6524 <= 0),
// one of the listed animations plays, the component is inactive, or upper animation 0x100 plays in a stance
// (carrying a class kClass_Enemy object in state 0x30 just returns). With the charge enabled (+0xf0 -> +0x2824):
// above 0.55 s in a stance the charge animation 0x5b01 is set and the glow effect re-attached to the hand node;
// above 0.25 s without a stance (and not in 0x5c00/0x5b01) stance kind 3 is entered.
extern "C" void fn_8012DCDC(Ability* s)
{
    int a0 = (S16)ts_GetCurrentScript(s->pl->model, 0);
    int a1 = (S16)ts_GetCurrentScript(s->pl->model, 1);
    int st = fn_801152A8(s->pl);
    s->pl->charge += gTime.dt;
    if (fn_80119790(s->pl, 1)) return;
    if (s->pl->m210 > 2 || s->pl->m6524 <= 0) {
        fn_8012D804(s, 0);
        return;
    }
    if (s->pl->held && IsType(s->pl->held, kClass_Enemy) && s->pl->held->state == 0x30) return;
    if (a0 == 0x5600 || a0 == 0x5601 || a0 == 0x4200 || a0 == 0x3f00 || a0 == 0x3f01 || a0 == 0x3e04 ||
        a0 == 0x3e05 || a0 == 0x3e06 || a0 == 0x5c00 || a0 == 0x6a00 || !fn_8010F17C(s->pl) ||
        (a1 == 0x100 && st != 0)) {
        fn_8012D804(s, 0);
        return;
    }
    if (!s->mount->on) return;
    if (s->pl->charge > 0.55f && st != 0) {
        fn_802ABF14(s->pl->model, 0, 0x5b01);
        void* h = AvatarGetScriptVarInt(s->pl, "thwarkChargeEmitterHandle", 0);
        if (h) {
            fn_80287308(h);
            void* node = Skeleton__GetBoneById(s->pl->model->nodes, fn_8011551C(s->pl));
            h = fn_80286054("thwarkChargedUp", s->pl, node, 0.0f, 0.9f);
            CActor_SetAnimScriptVarInt(s->pl, "thwarkChargeEmitterHandle", h, 0);
        }
    } else if (s->pl->charge > 0.25f && st == 0 && a0 != 0x5c00 && a0 != 0x5b01) {
        fn_8012D804(s, 3);
    }
}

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
void CActor_SetAnimScriptVarInt(Player*, const char*, int, int);   // set an animation input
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
}
static inline bool HasPower(Player* p, float cost) { return fn_80182684(p->inv, 0x14) >= cost; }

// Variant of fn_8012DA74 (stance update of a player component) for the second weapon: skipped during animations
// 0x5c00/0x3e04/0x4401 or while inactive; a pending request is acknowledged. The prompt shows kind 0x2a when more
// than one charge is held, else 0x29. A charge above 0.55 s in a stance releases (kind 7 when paid, else 6);
// otherwise the cost is taken (or the prompt reset) and, every 0.5 s, the quick move 0x602/0x6a00 is played.
extern "C" void fn_8012DF40(Ability* s)
{
    int a0 = (S16)ts_GetCurrentScript(s->pl->model, 0);
    int st = fn_801152A8(s->pl);
    if (a0 == 0x5c00 || a0 == 0x3e04 || a0 == 0x4401) return;
    if (!fn_8010F17C(s->pl)) return;
    if (fn_80119790(s->pl, 1)) {
        fn_80119780(s->pl, 1);
        return;
    }
    if (s->pl->m6524 <= 1) CActor_SetAnimScriptVarInt(s->pl, "grenadeType", 0x29, 0);
    else CActor_SetAnimScriptVarInt(s->pl, "grenadeType", 0x2a, 0);
    if (s->pl->charge > 0.55f && st != 0) {
        s->pl->charge = 0.0f;
        if (fn_8011A730(s->pl->inv) && HasPower(s->pl, s->pl->cost)) {
            fn_8011B0F8(s->pl->inv, 0, s->pl->cost);
            fn_8012D804(s, 7);
        } else {
            fn_8012D804(s, 6);
        }
        return;
    }
    if (fn_8011A730(s->pl->inv) && HasPower(s->pl, s->pl->cost)) fn_8011B0F8(s->pl->inv, 0, s->pl->cost);
    else CActor_SetAnimScriptVarInt(s->pl, "grenadeType", 0x29, 0);
    if (gTime.time > s->next) {
        s->pl->charge = 0.0f;
        fn_80115318(s->pl, 6);
        CAvatar_StartAnimation(s->pl, 0x602, 1, 1, 1, 1);
        CAvatar_StartAnimation(s->pl, 0x6a00, 1, 1, 0, 1);
        fn_80115318(s->pl, 0);
        s->next = gTime.time + 0.5f;
    }
}

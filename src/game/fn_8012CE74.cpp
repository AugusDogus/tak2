#include "port/types.h"
struct TypeId { S32 value, mask; };
struct Actor { S32 type; char pad4[0x1f8]; S32 state; };
struct Model { char pad[0x104]; U32 flags; };
struct Inv;
struct Player {
    char pad[0x80]; GP(Model) model; char pad84[0x18c]; S32 m210; char pad214[0x104]; F32 m318;
    char pad31c[0x58dc]; GP(Inv) inv; char pad5bfc[0x768]; GP(Actor) held; char pad6368[0x1bc]; S32 m6524;
};
struct Ability { GP(Player) pl; };
extern "C" {
extern TypeId kClass_Enemy[];               // class id / mask
extern S32 lbl_80405124[2];             // input name (small data)
int fn_8010F17C(Player*);
void CActor_SetAnimScriptVarInt(Player*, const char*, int, int);
int CAvatar_StartAnimation(Player*, int, int, int, int, int);   // start a move
int fn_80119790(Player*, int);
int fn_8011A730(Inv*);
int fn_8011B0F8(Inv*, int, float);
int fn_8011B814(Inv*, int, int);
int fn_8011B9B8(Inv*, int, int, float);
void fn_8012EC78(Ability*, int);
int fn_8012ED18(Ability*, S32*, int);
float fn_80182684(Inv*, int);
int ts_GetCurrentScript(Model*, int);
}
static inline bool IsType(Actor* o, TypeId* t) { return (o->type & t->mask) == t->value; }
static inline bool HasPower(Player* p, float cost) { return fn_80182684(p->inv, 0x14) >= cost; }
// Throw input of a player ability block (s; *s = player). Skipped while a request is pending, the player's state
// +0x210 is above 2, the block is inactive, or an object of class kClass_Enemy in state 0x30 is carried. The
// input is armed (fn_8012EC78 2) and tested; when pressed: with more than three charges and enough power (+0x318)
// the power throw flag 0x40000 of the model's +0x104 is set and the cost taken, else the flag is cleared; the
// meter channel 5 is reset, the prompts updated (kind 6 during animation 0x3e01, else 5), animations 0x3e01/0x3e02
// lead into move 0x3e00, and the input is released.
extern "C" void fn_8012CE74(Ability* s)
{
    int anim = (S16)ts_GetCurrentScript(s->pl->model, 0);
    if (fn_80119790(s->pl, 1)) return;
    if (s->pl->m210 > 2) return;
    if (!fn_8010F17C(s->pl)) return;
    if (s->pl->held && IsType(s->pl->held, kClass_Enemy) && s->pl->held->state == 0x30) return;
    fn_8012EC78(s, 2);
    if (!fn_8012ED18(s, lbl_80405124, 2)) return;
    if (s->pl->m6524 > 3 && fn_8011A730(s->pl->inv) && HasPower(s->pl, s->pl->m318)) {
        s->pl->model->flags |= 0x40000;
        fn_8011B0F8(s->pl->inv, 0, s->pl->m318);
    } else {
        s->pl->model->flags &= ~0x40000;
    }
    fn_8011B9B8(s->pl->inv, 5, 0, 1.0f);
    fn_8011B814(s->pl->inv, 5, 0);
    CActor_SetAnimScriptVarInt(s->pl, "rattleSwingRequest", 2, 0);
    if (anim == 0x3e02) CActor_SetAnimScriptVarInt(s->pl, "thwarkSwingState", 5, 0);
    else if (anim == 0x3e01) CActor_SetAnimScriptVarInt(s->pl, "thwarkSwingState", 6, 0);
    else CActor_SetAnimScriptVarInt(s->pl, "thwarkSwingState", 5, 0);
    if (anim == 0x3e01 || anim == 0x3e02) CAvatar_StartAnimation(s->pl, 0x3e00, 1, 1, 0, 1);
    fn_8012EC78(s, 0);
}

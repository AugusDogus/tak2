#include "port/types.h"
extern "C" char lbl_8035FAA4[], lbl_8035FAB0[];   // input names
struct Player;
struct Meter;
extern "C" {
int fn_8010F17C(Player*);
void CActor_SetAnimScriptVarInt(Player*, const char*, int, int);
int AvatarGetScriptVarInt(Player*, const char*, int);
float fn_8011518C(Player*, const char* name, int b);
int CAvatar_StartAnimation(Player*, int, int, int, int, int);   // hit reaction / move start
int fn_8011A730(Meter*);
int fn_8011B0F8(Meter*, int, float);
float fn_80182684(Meter*, int);
int ts_GetCurrentScript(void*, int);          // current animation id of a channel
}
struct Player {
    char p0[0x80];
    GP(void) anim;
    char p84[0x21c - 0x84];
    F32 f21c;
    char p220[0x304 - 0x220];
    F32 cost;
    char p308[0x5bf8 - 0x308];
    GP(Meter) meter;
    char p5bfc[0x6524 - 0x5bfc];
    S32 health;
};
struct Comp {
    GP(Player) pl;
};
static inline bool Has(Meter* m, float cost) { return fn_80182684(m, 0x14) >= cost; }
// Attack input of a player component (s; *s = player; alt picks the second charged move): outside the playable
// state both inputs are just consumed. Otherwise a press of the second input with the first held at level 1..3
// (and the lower-body animation not already 0x403 / 0x404) starts an attack: by the stick value (below or from
// 0.002) a forward or standing one, upgraded to its charged form when the item meter allows (cost player+0x304,
// at least 5 health).
extern "C" void fn_8012C2CC(Comp* s, int alt)
{
    if (s->pl->f21c == 0.0f || !fn_8010F17C(s->pl)) {
        CActor_SetAnimScriptVarInt(s->pl, lbl_8035FAA4, 0, 1);
        CActor_SetAnimScriptVarInt(s->pl, lbl_8035FAB0, 0, 1);
        return;
    }
    ts_GetCurrentScript(s->pl->anim, 0);
    S16 low = ts_GetCurrentScript(s->pl->anim, 1);
    if (AvatarGetScriptVarInt(s->pl, lbl_8035FAB0, 1) == 1) {
        int n = AvatarGetScriptVarInt(s->pl, lbl_8035FAA4, 1);
        float speed = fn_8011518C(s->pl, "longitudinalSpeed", 0);
        switch (n) {
        case 0:
            break;
        case 1:
        case 2:
        case 3:
            if (low == 0x403 || low == 0x404)
                break;
            if (!(speed >= 0.002)) {
                if (fn_8011A730(s->pl->meter) && Has(s->pl->meter, s->pl->cost) && s->pl->health > 4) {
                    fn_8011B0F8(s->pl->meter, 0, s->pl->cost);
                    if (alt == 0)
                        CAvatar_StartAnimation(s->pl, 0x4302, 1, 1, 0, 1);
                    else
                        CAvatar_StartAnimation(s->pl, 0x4307, 1, 1, 0, 1);
                } else
                    CAvatar_StartAnimation(s->pl, 0x4301, 1, 1, 0, 1);
                CAvatar_StartAnimation(s->pl, 0x402, 1, 1, 1, 1);
            } else {
                if (fn_8011A730(s->pl->meter) && Has(s->pl->meter, s->pl->cost) && s->pl->health > 4) {
                    fn_8011B0F8(s->pl->meter, 0, s->pl->cost);
                    CAvatar_StartAnimation(s->pl, 0x404, 1, 1, 1, 1);
                    if (alt == 0)
                        CAvatar_StartAnimation(s->pl, 0x4306, 1, 1, 0, 1);
                    else
                        CAvatar_StartAnimation(s->pl, 0x4308, 1, 1, 0, 1);
                } else {
                    CAvatar_StartAnimation(s->pl, 0x403, 1, 1, 1, 1);
                    CAvatar_StartAnimation(s->pl, 0x4305, 1, 1, 0, 1);
                }
            }
        }
    }
}

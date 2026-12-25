#include "port/types.h"
#include "math/vec.h"
struct Clock { char p0[0x1c]; F32 dt; };
struct AnimTrack { char p0[0xa]; S16 id; };
struct Model { char p0[2]; U16 flags; char p4[0xec]; GP(AnimTrack) track; };
struct Player {
    char pad[0x34]; Vec3f pos; char p40[0x40]; GP(Model) model; char p84[0x2a8]; S32 state; GP(char) pad330;
    char p334[0x5dc8]; S32 hud; char p6100[0x22e]; U8 bone;
};
struct Rec { U32 flags; S32 icon; char p8[0xc8]; };
struct Slot { F32 amount; U32 flags; F32 max; };
struct SlotSet {
    Slot s[33];
    Slot& operator[](int i) { return s[i]; }
    float Amount(int i) const { return s[i].amount; }
};
struct Inv {
    S32 on; S32 pending; S32 shown; F32 shownAmount; F32 m10, m14;
    SlotSet slots;
    GP(Rec) recs; char p1a8[8]; S32 mode; char p1b4[4]; S32 cur; char p1bc[0xc]; S32 a1c8, b1cc, a1d0, b1d4; F32 a1d8, b1dc;
    char p1e0[0x18]; GP(void) sphere; Vec3f at; char p208[4]; U32 blink; char p210[0xc]; GP(Player) o;
};
extern "C" {
extern Clock gTime[];             // game clock
extern Rec lbl_803764E4[];               // power table
int fn_80119C88(char*);
void fn_8011BC54(Inv*, int, U32, float);            // use up an amount
void fn_8011ACC8(Inv*, int);
void fn_8011AE4C(Inv*, int);
void fn_8004FADC(Player*, int, int, U32, int);
void fn_8004FD80(Player*, int);
void fn_8004FD84(Player*, int);
void fn_8004F8BC(void);
int fn_801C0A78(const char*, Vec3f*, int, int);
int ParticleEffect_Spawn(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);   // spawn effect
Vec3f CActor_GetBonePos(Player*, int);
void* ParticleEmitter_Create(const char* name, Vec3f* pos, int, int, int, int, int, int, int);  // spawn
int ParticleEmitter_Kill(void*);
}
static inline float Min(float a, float b) { if (b < a) return b; return a; }
static inline void Approach(F32& v, float to, float step)
{
    if (v > to) {
        v -= step;
        if (v < to) v = to;
    } else if (v < to) {
        v += step;
        if (v > to) v = to;
    }
}
// Per-frame update of the player's power set (p): timers at +0x10/+0x14, the selected power's HUD entry, the two
// pending slot changes and the marker sphere of power 13.
extern "C" int fn_8011B3E8(Inv* p)
{
    float dt = gTime->dt;
    if (fn_80119C88(p->o->pad330)) p->blink ^= 1;
    if (!(__builtin_fabsf(p->slots.Amount(29)) < 1e-7f)) {
        p->slots[20].max = p->slots[20].amount = 2000.0f;
        fn_8011BC54(p, 29, 0, Min(p->slots.Amount(29), gTime->dt));
    }
    if (p->m10 > 0.0f) {
        p->m10 -= dt;
        if (p->m10 < 0.0f) {
            p->m10 = 0.0f;
            p->pending = 0;
        }
    }
    if (p->m14 > 0.0f && p->o->state != 2 && p->o->model->track->id != 0x200) {
        Approach(p->m14, 0.0f, gTime->dt);
        if (p->m14 == 0.0f) {
            fn_801C0A78("tak_to_gremlin", &p->o->pos, 0, 0);
            ParticleEffect_Spawn("2TAK_CHANGE", &p->o->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            fn_8011BC54(p, p->cur, 0, 1.0f);
        }
    }
    if (p->pending != p->shown || !(__builtin_fabsf(p->slots.Amount(p->pending) - p->shownAmount) < 1e-7f)) {
        fn_8004FADC(p->o, p->o->hud, lbl_803764E4[p->pending].icon, (p->recs[p->pending].flags & 0x10) ? (U32)p->slots.Amount(p->pending) : 0, 0);
        p->shown = p->pending;
        p->shownAmount = p->slots.Amount(p->pending);
    }
    if (p->on) fn_8004FD84(p->o, p->o->hud);
    else fn_8004FD80(p->o, p->o->hud);
    if (p->b1d4 != p->b1cc) {
        p->b1dc -= dt;
        if (p->b1dc < 0.0f) fn_8011ACC8(p, p->b1cc);
    }
    if (p->a1d0 != p->a1c8) {
        p->a1d8 -= dt;
        if (p->a1d8 < 0.0f) fn_8011AE4C(p, p->a1c8);
    }
    fn_8004F8BC();
    if (p->mode == 13 && (p->o->model->flags & 1) == 0) {
        const char* name = "Sphere";
        p->at = CActor_GetBonePos(p->o, p->o->bone);
        Vec3f& at = p->at;
        at.y += 0.1f;
        if (!p->sphere) p->sphere = ParticleEmitter_Create(name, &at, 0, 0, 0, 0, 0, 0, -1);
    } else if (p->sphere) {
        ParticleEmitter_Kill(p->sphere);
        p->sphere = 0;
    }
}

#include "port/types.h"
#include "math/vec.h"
struct Desc { char pad[0xb]; U8 kind; };
struct Model {
    char pad0[0xf0];
    GP(Desc) desc;                       // +0xf0
    char padf4[0x104 - 0xf4];
    U32 flags;                           // +0x104
};
struct Player {
    char pad0[0x34];
    Vec3f pos;                           // +0x34
    char pad40[0x80 - 0x40];
    GP(Model) model;                     // +0x80
    char pad84[0x330 - 0x84];
    GP(char) pad;                        // +0x330
    char pad334[0x36c - 0x334];
    F32 heading;                         // +0x36c
    const Vec3f& Pos() const { return pos; }
};
struct Ride {
    GP(Player) player;
    char pad4[0x95c - 4];
    S32 wasGrounded, m960, m964;         // +0x95c
    char pad968[0x978 - 0x968];
    S32 wind, wind2, scrape;             // +0x978 loop sounds
    char pad984[0x9b4 - 0x984];
    F32 m9b4;                            // +0x9b4
    char pad9b8[0x9cc - 0x9b8];
    F32 baseSpeed;                       // +0x9cc
    char pad9d0[0x9d8 - 0x9d0];
    F32 turn;                            // +0x9d8
    char pad9dc[0x9e8 - 0x9dc];
    F32 maxSpeed;                        // +0x9e8
    char pad9ec[0xa18 - 0x9ec];
    F32 boost;                           // +0xa18 seconds left
    char pada1c[0xa28 - 0xa1c];
    F32 energy, strength;                // +0xa28
    char pada30[0xa50 - 0xa30];
    F32 boostGain, maxLean, lean;        // +0xa50
    S32 trick;                           // +0xa5c
    char pada60[0xbec - 0xa60];
    F32 speed, mbf0;                     // +0xbec
    char padbf4[0xcbc - 0xbf4];
    Vec3f normal;                        // +0xcbc
};
struct HitRec {
    S32 obj, sub;
    char rest[0x44 - 8];
    HitRec() { sub = 0; }
};
extern "C" {
extern F32 lbl_80406F88;                 // degrees to radians
int fn_80119C38(char*, int);             // button pressed
int fn_80171538(Ride*, Vec3f*, Vec3f*, HitRec*, F32*, int);   // out a4=18 a5=1   (ground probe)
void fn_80175EEC(Ride*, Vec3f*, float);  // in a2=3
void fn_80176290(Ride*, float);
void fn_80176A30(Ride*);
int fn_801C0D58(int handle, float vol);
}
static inline void SubY(Vec3f& v, float d) { v.y -= d; }
// Board ride, grounded update: loop sound volumes (wind, carving wind from the speed over its limit, scrape from the
// turn rate), slope and speed, a ground probe that keeps the rider on the surface, the boost button (half a unit of
// boost energy buys 3 s of boost) and the boosted speed.
extern "C" void fn_80175B5C(Ride* s, Model* model, float dt)
{
    s->m9b4 = 0.0f;
    if (!s->wasGrounded) fn_80176A30(s);
    if (!(__builtin_fabsf(s->speed) <= 2.0f)) fn_801C0D58(s->wind, __builtin_fabsf(s->speed) * 0.15f / s->maxSpeed + 0.1f);
    else fn_801C0D58(s->wind, 0.0f);
    if (!(__builtin_fabsf(s->speed) <= 2.0f) && s->m964 && s->trick != 2)
        fn_801C0D58(s->wind2, __builtin_fabsf(s->speed) * 0.25f / s->maxSpeed + 0.5f);
    else fn_801C0D58(s->wind2, 0.0f);
    if (!(__builtin_fabsf(s->turn) <= 0.1f) && !(__builtin_fabsf(s->speed) <= 4.0f)) {
        float full = lbl_80406F88 * 180.0f;
        float v = __builtin_fabsf(s->turn) * s->maxLean / full * 0.75f;
        if (!(v <= 0.4f)) v = 0.4f;
        fn_801C0D58(s->scrape, v);
    } else fn_801C0D58(s->scrape, 0.0f);
    if (s->trick != 2) {
        fn_80175EEC(s, &s->normal, s->player->heading);
        fn_80176290(s, dt);
        PORT_TEMP0(HitRec, rec);
        Vec3f up(0.0f, 1.0f, 0.0f);
        PORT_TEMP(Vec3f, pos)(s->player->pos);
        PORT_TEMP(Vec3f, dir)(up);
        PORT_TEMP0(F32, depth);
        if (fn_80171538(s, &pos, &dir, &rec, &depth, 0)) SubY(s->player->pos, depth);
    }
    if (fn_80119C38(s->player->pad, 0x10) && !(s->energy <= 0.0f) && s->player->model->desc->kind != 6 && !(s->energy < 0.5f)) {
        s->energy -= 0.5f;
        s->strength += 0.5f;
        s->boost = 3.0f;
    }
    if (!(s->boost <= 0.0f) && !s->m964) {
        float k = s->strength * 1.8f + 0.1f;
        if (!(k <= 1.0f)) k = 1.0f;
        s->speed = s->baseSpeed * s->boostGain * k + s->baseSpeed;
    } else {
        s->strength = 0.0f;
        s->boost = 0.0f;
    }
    model->flags |= 0x10000000;
    s->mbf0 = 0.0f;
}

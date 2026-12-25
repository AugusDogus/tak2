#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct TypeId { S32 value, mask; };
struct Bone { char pad0[0x48]; Vec3f push; void SetPush(const Vec3f& v) { push = v; } char pad54[0x18]; };
struct Chain { char pad0[8]; S32 count; char padc[0x30]; GP(Bone) bones; };
struct ChainRef { GP(Chain) chain; };
struct AnimState { char pad0[4]; U8 flags; char pad5[5]; S16 id; };
struct Model { char pad0[0xf0]; GP(AnimState) cur; char padf4[8]; GP(AnimState) state; };
struct Anim { char pad[0x48]; VS1(a) virtual int Busy(); };
struct AnimRef { GP(Anim) anim; };
struct Actor {
    S32 type; char pad4[0x30]; Vec3f pos; char pad40[0x40]; GP(Model) model; char pad84[0x1c]; GP(ChainRef) chain;
    char pada4[0x13c]; S32 f1e0; char pad1e4[0x18]; S32 state; char pad200[0x4fc];
    S32 f6fc; S32 f700; char pad704[0x20]; S32 f724; char pad728[0x18]; S32 f740; S32 f744;
    S32 f748; S32 f74c; S32 f750; char pad754[0x60]; S32 hp;
    int InState(int s) const { return state == s; }
    Vec3f From(const Vec3f& p) const { return pos - p; }
    Vec3f To(const Vec3f& p) const { return p - pos; }
    int Is(const TypeId& t) const { return (type & t.mask) == t.value; }
};
extern "C" {
extern TypeId kClass_Avatar[];       // message/actor type
void ts_SetVarInt(Model*, int, const char*, int);
int fn_80207C04(Actor*, Actor*, AnimRef*, char*, Vec3f*, float, float, int, int, int);
void fn_8008FAFC(Actor*, int);
void fn_8008F3E8(Actor*);
void fn_8008E2D4(Actor*, Vec3f*);
void fn_8008E868(Actor*);
void fn_8008D7F0(Actor*, Vec3f*);
void fn_8020B464(Actor*, int, int, Actor*);
}
// Per-frame hit-reaction handler (self+0x740 hit pending, +0x750 reaction kind, +0x7b4 stun counter, +0x6fc/+0x700
// reaction mode): pushes the hit direction into the chain records or picks the follow-up behaviour, then falls
// through to the base handler fn_80207C04 unless a pending hit was consumed.
extern "C" int fn_8008C35C(Actor* self, Actor* o, AnimRef* ar, char* a3, Vec3f* dir, float f1, float f2, int a5, int a6, int a7)
{
    Vec3f d;
    if (ar->anim && !ar->anim->Busy()) {
        int match = 0;
        if (self->f740) {
            if (o->Is(kClass_Avatar[0])) {
                int m = o->model->cur->id;
                switch (self->f750) {
                case 0: if (o->f1e0 & 8) match = 1; break;
                case 1: if (m == 0x5600 || m == 0x5601) match = 1; break;
                case 2: if (m == 0x4400 || m == 0x4401) match = 1; break;
                case 3: if (m == 0x3f00) match = 1; break;
                case 4: if (m == 0x3e04) match = 1; break;
                case 6: if (m == 0x3e05 || m == 0x3e06) match = 1; break;
                case 7: if (m == 0x6b00 || m == 0x6c00) match = 1; break;
                }
            }
        }
        if (self->f740 && match && self->state == 0x41) {
            self->f740 = 0;
            self->f724 = 1;
            U8 saved = self->model->state->flags;
            self->model->state->flags |= 2;
            ts_SetVarInt(self->model, 3, "iHits", self->hp);
            self->model->state->flags = saved;
            fn_80207C04(self, o, ar, a3, dir, f1, f2, a5, a6, a7);
            return 1;
        }
        if (self->f724 || match) {
            if (self->f740) self->hp = 1;
            if (self->f6fc) {
                if (self->chain && self->chain->chain) {
                    Chain* c = self->chain->chain;
                    Vec3f v = *dir;
                    v *= -250.0f;
                    for (int i = 1; i < c->count; i++) c->bones[i].SetPush(v);
                }
                self->hp--;
                if (self->hp <= 0) {
                    if (self->f6fc) fn_8008FAFC(self, 6);
                    d = self->From(o->pos);
                    d.Normalize();
                    d *= 1.5f;
                    fn_8008E2D4(self, &d);
                } else {
                    if (self->f6fc) fn_8008FAFC(self, 3);
                }
            } else if (self->f700) {
                if (self->hp > 0) fn_8008F3E8(self);
                self->hp--;
            } else {
                self->f74c++;
                if (self->f74c >= self->f748) {
                    d = self->From(o->pos);
                    d.Normalize();
                    d *= 1.5f;
                    if (self->InState(0xd9) || self->InState(0xda)) fn_8008E868(self);
                    else fn_8008D7F0(self, &d);
                } else {
                    fn_8020B464(self, 0x200a3, 0, self);
                }
            }
        }
    }
    if (self->state != 0x41 || !self->f740)
        fn_80207C04(self, o, ar, a3, dir, f1, f2, a5, a6, a7);
    return 1;
}

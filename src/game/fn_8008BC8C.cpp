#include "port/types.h"
#include "math/vec.h"
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline void Norm(Vec3f& d) { float l = d.Length(); d *= 1.0f / l; }
static inline Vec3f Unit(const Vec3f& v) { Vec3f d(v); Norm(Self(d)); return d; }
static inline Vec3f Row2(const Mtx33& M) { return Vec3f(M.m[6], M.m[7], M.m[8]); }
struct TypeId { S32 value, mask; };
struct Flags {
    U32 v;
    Flags(const Flags& o) : v(o.v) {}
    bool Has(const Flags& o) const { return (v & o.v) != 0; }
};
struct HitRec { S32 kind; };
struct HitInfo { GP(HitRec) rec; };
struct Msg {
    S32 type; char pad4[0xc]; Flags flags; char pad14[0x20]; Vec3f pos; Mtx33 rot; Vec3f vel;
    char pad70[0x124]; char snd194[0x68]; S32 id; char pad200[0x4c]; Vec3f speed; char pad258[0xf0]; char snd348[4];
    GP(HitInfo) hit; char pad350[0x18c]; F32 power;
    int Is(const TypeId& t) const { return (type & t.mask) == t.value; }
    const Mtx33& Rot() const { return rot; }
    Vec3f Dir() const { return Row2(rot); }
};
struct Actor {
    char pad0[0x64]; Vec3f v64; char pad70[0x148]; char name[0x314]; Vec3f vel; char pad4d8[0x220];
    S32 kind; S32 f6fc; S32 f700; S32 f704; S32 f708; S32 f70c; S32 f710; S32 f714; S32 f718; S32 f71c;
    S32 f720; S32 f724; S32 f728; S32 f72c; S32 f730; S32 f734; S32 f738; S32 f73c; S32 f740; S32 f744;
    S32 f748; S32 f74c; S32 f750; S32 f754; S32 f758; S32 f75c; S32 f760; S32 f764; S32 f768; char pad76c[0x48];
    S32 hp;
};
extern "C" {
extern TypeId kClass_Protagonist[], kClass_Missile[], kClass_Avatar[], kClass_Catapult[], kClass_Mover[];   // message types
extern Vec3f lbl_803D613C[];
extern char gEvents[];
extern Flags lbl_80405BFC;
void fn_8008D7F0(Actor*, Vec3f*);
void fn_8008F990(Actor*, int, Vec3f*);
void fn_8008F3E8(Actor*);
int strcasecmp(const char*, const char*);
void fn_8020B464(Actor*, int, int, Actor*);
void fn_8008D518(Actor*);
void fn_80090034(Actor*);
void fn_80090BC4(Actor*);
void fn_80091754(Actor*);
void CEventDispatcher_Send(char*, int, int, Actor*, char*);
void fn_8008EC84(Actor*, const Vec3f&, const Vec3f&);
}

// Hit/damage message handler of an actor (message m): picks the reaction from the message type
// (value/mask pairs lbl_803C5xxx), the actor's state flags and the message payload.
extern "C" void fn_8008BC8C(Actor* r, Msg* m)
{
    if (r->f73c) {
        if ((r->vel * r->vel).Ref().Sum() > 4.0f) {
            fn_8008D7F0(r, &r->v64);
            return;
        }
    }
    if (!m->Is(kClass_Protagonist[0])) return;
    if (m->Is(kClass_Missile[0])) {
        int k = m->hit->rec->kind;
        switch (k) {
        case -1:
            return;
        case 0x36:
            if (!r->f730) return;
            fn_8008D7F0(r, lbl_803D613C);
            return;
        case 0x3b:
            if (!r->f740) return;
            if (r->f750 != 8) return;
            fn_8008D7F0(r, lbl_803D613C);
            return;
        default: {
            if (!r->f728) {
                if (!r->f710) return;
                if (k != 0x3d) return;
            }
            Vec3f v; Zero(v); SetY(v, -1.0f);
            r->hp--;
            if (r->hp <= 0) {
                if (r->f6fc) fn_8008F990(r, 4, &v);
                if (r->f700) {
                    if (r->hp == 0) fn_8008F3E8(r);
                } else
                    fn_8008D7F0(r, &v);
            } else {
                if (r->f6fc) fn_8008F990(r, 2, &v);
                if (r->f700) fn_8008F3E8(r);
                if (strcasecmp(r->name, "spawn generator exp") == 0) fn_8020B464(r, 0x200a3, 0, r);
            }
            return;
        }
        }
    }
    if (m->Is(kClass_Avatar[0])) {
        if (r->f738 != 1) return;
        if (r->kind >= 1 && r->kind <= 6) {
            Vec3f v = m->vel;
            fn_8008D7F0(r, &v);
            if (r->f768 != 1) return;
            if (r->kind == 1 || r->kind == 2) fn_80090034(r);
            else if (r->kind == 3 || r->kind == 4) fn_80090BC4(r);
            else if (r->kind == 5 || r->kind == 6) fn_80091754(r);
        } else
            fn_8008D518(r);
        return;
    }
    if (m->flags.Has(lbl_80405BFC)) {
        if (m->Is(kClass_Catapult[0])) {
            if (!r->f70c) return;
            CEventDispatcher_Send(gEvents, 0x20036, 0, r, m ? m->snd348 : 0);
            Vec3f v(0.0f, 0.0f, m->speed.Length() * 1.5f);
            v = v * m->Rot();
            fn_8008D7F0(r, &v);
        } else if (m->Is(kClass_Mover[0])) {
            if (m->id != 0x26 && m->id != 0x1a) return;
            if (!r->f708 && !r->f714) return;
            CEventDispatcher_Send(gEvents, 0x20036, 0, r, m ? m->snd194 : 0);
            float f = m->power;
            if (!(f >= 3.0f)) {
                if (!r->f714) return;
            }
            Vec3f v(0.0f, 0.0f, f * 1.5f);
            v = v * m->Rot();
            fn_8008D7F0(r, &v);
        }
    } else if (m->Is(kClass_Mover[0])) {
        if (r->f720) {
            if (m->id != 0xc2) return;
            fn_8008EC84(r, m->pos, Unit(m->Dir()));
        } else {
            if (m->id != 0xbb) return;
            CEventDispatcher_Send(gEvents, 0x20036, 0, r, m ? m->snd194 : 0);
        }
    }
}

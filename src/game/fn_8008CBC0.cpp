#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline void Norm(Vec3f& d) { float l = d.Length(); d *= 1.0f / l; }
static inline Vec3f Unit(const Vec3f& v) { Vec3f d(v); Norm(Self(d)); return d; }
static inline Vec3f Row2(const Mtx33& M) { return Vec3f(M.m[6], M.m[7], M.m[8]); }
static inline float LenXZ(const Vec3f& d) { return sqrtf(d.x * d.x + d.z * d.z); }
static inline float LenSq(const Vec3f& d) { return (d * d).Ref().Sum(); }
static inline float Min(float a, float b) { if (!(a >= b)) return a; return b; }
static inline float MinSide(const Vec3f& v) { return Min(v.x, Min(v.y, v.z)); }
struct Box {
    Vec3f lo, hi;
    Vec3f Size() const { return hi - lo; }
};
struct Sphere { S32 pad; Vec3f c; F32 r; Box box; };
struct LodSet { GP(Sphere) s0; GP(Sphere) s1; GP(Sphere) s2; };
struct LodDist { S32 pad[2]; F32 d0, d1; };
struct Shape {
    VS6(a)
    virtual Box* Bounds();               // slot 7
};
struct Script { S32 pad; U8 flags; };
// Visual instance.
struct Inst {
    U8 b0, flags; U16 mode; char pad4[0x74];
    union { GP(Shape) shape; GP(Sphere) sphere; GP(LodSet) lods; GP(LodDist) dist; };
    char pad7c[0x80]; GP(Script) script;
    Sphere* Lod(float d)
    {
        if (!(mode & 4)) return sphere;
        if (!(d >= dist->d0)) return lods->s0;
        if (!(d >= dist->d1)) return lods->s1;
        return lods->s2;
    }
    Box* Bounds(float d)
    {
        if (flags & 0x20) return shape->Bounds();
        return &Lod(d)->box;
    }
};
struct Prop {
    char pad0[0x34]; Vec3f pos; Mtx33 rot; char pad64[0x1c]; GP(Inst) inst; char pad84[0x110]; char snd194[0x68];
    S32 id; char pad200[0x524]; S32 f724; char pad728[8]; S32 f730; S32 f734; char pad738[8]; S32 f740;
    char pad744[0xc]; S32 f750; char pad754[8]; S32 f75c; char pad760[0x30]; F32 f790; char pad794[4]; S32 f798;
    char pad79c[8]; F32 f7a4; char pad7a8[8]; S32 f7b0; S32 f7b4;
};
// Payload of the area attack message 0x200c6.
struct Attack { Vec3f pos; S32 pad; F32 range; S32 pad14[2]; S32 kind; };
// Payload of the blast message 0xb0015.
struct Blast { S32 kind, who; Vec3f pos; F32 half, radius, power; S32 on; };
struct Actor {
    char pad0[0x34]; Vec3f pos; Mtx33 rot;
    Vec3f Dir() const { return Row2(rot); }
};
struct Finder { char pad0[0x20]; GP(Prop) found; };
extern "C" {
extern S32 lbl_80405F88;                 // random seed
extern char gEvents[];              // message hub
void fn_8008D7F0(Prop*, Vec3f*);         // break apart
void fn_8008EC84(Prop*, const Vec3f&, const Vec3f&);  // spray debris
int fn_8002F420(Finder*, Prop*);
void CEventDispatcher_Send(char*, int, Prop*, Prop*, char*);
float RandRange(S32* seed, float lo, float hi);
void fn_8020B464(Prop*, int, void*, void*);   // base class handler
void ts_SetVarInt(Inst*, int, const char*, int);
}
// The juju-powered variant (id 0x41) is collected instead of broken.
static inline void Collect(Prop* o)
{
    o->f740 = 0;
    o->f724 = 1;
    U8 old = o->inst->script->flags;
    o->inst->script->flags |= 2;
    ts_SetVarInt(o->inst, 3, "iHits", o->f7b4);
    o->inst->script->flags = old;
    CEventDispatcher_Send(gEvents, 0x2000f, o, o, o->snd194);
}
// Breakable object message handler: area attacks (0x200c6) break it by attack kind and range, 0x20031 / 0x2000c arm the
// break timer, 0x20142 sprays debris along the sender's forward axis, 0x200dc answers a find request, and a blast
// (0xb0015) within reach arms a short random timer. Everything else goes to the base handler.
extern "C" void fn_8008CBC0(Prop* o, int msg, void* data, void* sender)
{
    if (msg == 0xa014e) {
        o->f798 = 1;
        o->f7a4 = 0.001f;
    }
    if (msg == 0x200c6) {
        if (o->inst->mode & 1) return;
        if (o->f740) {
            Attack* a = (Attack*)data;
            PORT_TEMP0(Vec3f, d);
            d = o->pos - a->pos;
            if (a->kind == 0x32) {
                if (!(LenXZ(d) >= a->range)) {
                    d.Normalize();
                    d *= 1.5f;
                    fn_8008D7F0(o, &d);
                }
            } else if (o->f750 == 5) {
                if (a->kind == 0x2e && !(LenXZ(d) >= a->range)) {
                    if (o->id == 0x41) Collect(o);
                    else {
                    d.Normalize();
                    d *= 1.5f;
                    fn_8008D7F0(o, &d);
                }
                }
            } else if (o->f750 == 3) {
                if (a->kind == 0x2d && !(LenXZ(d) >= a->range * 2.0f)) {
                    if (o->id == 0x41) Collect(o);
                    else {
                    d.Normalize();
                    d *= 1.5f;
                    fn_8008D7F0(o, &d);
                }
                }
            }
        }
    }
    if (msg == 0x20031) {
        if (o->id == 0xc5) {
            fn_8020B464(o, 0x20031, data, sender);
            return;
        }
        o->f75c = 1;
        o->f790 = 0.25f;
        return;
    }
    if (msg == 0x2000c) {
        if (o->id == 0xc5) {
            fn_8020B464(o, 0x2000c, data, sender);
            return;
        }
        o->f75c = 1;
        o->f790 = 0.0f;
        return;
    }
    if (msg == 0x20142) {
        Actor* m = (Actor*)data;
        fn_8008EC84(o, m->pos, Unit(m->Dir()));
        return;
    }
    if (msg == 0x200dc) {
        if (o->inst->mode & 1) return;
        Finder* f = (Finder*)data;
        if (fn_8002F420(f, o)) f->found = o;
        return;
    }
    if (!o->f7b0) {
        fn_8020B464(o, msg, data, sender);
        return;
    }
    if (msg == 0xb0015) {
        Blast* b = (Blast*)data;
        if (!o->f730) return;
        if (o->f75c) return;
        int ok = 1;
        if (!o->f734 && b->kind == 2) ok = b->who != 0x2a && b->who != 0x2b;
        if (!ok) return;
        Vec3f size = o->inst->Bounds(0.0f)->Size();
        float reach = MinSide(size);
        Vec3f d = b->pos - o->pos;
        float dist = LenSq(d);
        float r = b->half;
        if (o->id == 0xba) r = b->radius;
        float t = reach + r;
        if (!(dist >= t * t)) {
            o->f75c = 1;
            o->f790 = RandRange(&lbl_80405F88, 0.2f, 0.3f);
        }
        return;
    }
    fn_8020B464(o, msg, data, sender);
}

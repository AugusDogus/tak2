#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct TypeId { U32 value, mask; };
struct M4 {
    F32 m[4][4];
    M4& operator=(const M4& o)
    {
        m[0][0] = o.m[0][0];
        m[0][1] = o.m[0][1];
        m[0][2] = o.m[0][2];
        m[0][3] = o.m[0][3];
        m[1][0] = o.m[1][0];
        m[1][1] = o.m[1][1];
        m[1][2] = o.m[1][2];
        m[1][3] = o.m[1][3];
        m[2][0] = o.m[2][0];
        m[2][1] = o.m[2][1];
        m[2][2] = o.m[2][2];
        m[2][3] = o.m[2][3];
        m[3][0] = o.m[3][0];
        m[3][1] = o.m[3][1];
        m[3][2] = o.m[3][2];
        m[3][3] = o.m[3][3];
        return *this;
    }
    Vec3f Transform(const Vec3f& v) const
    {
        return Vec3f(v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0] + m[3][0],
                     v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1] + m[3][1],
                     v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2] + m[3][2]);
    }
    Vec3f Fwd() const { return Vec3f(m[2][0], m[2][1], m[2][2]); }
    Vec3f Pos() const { return Vec3f(m[3][0], m[3][1], m[3][2]); }
};
static inline Vec3f Sub(const Vec3f& v, float r) { return Vec3f(v.x - r, v.y - r, v.z - r); }
static inline Vec3f Add(const Vec3f& v, float r) { return Vec3f(v.x + r, v.y + r, v.z + r); }
struct Inst;
struct Sphere { S32 pad; Vec3f c; F32 r; };
struct LodSet { GP(Sphere) s0; GP(Sphere) s1; union { GP(Sphere) s2; F32 d0; }; F32 d1; };
struct Bounder {
    VS3(a)
    virtual void Update(Inst* i);               // vtable +0x20
    virtual void UpdateScaled(Inst* i, float s);   // vtable +0x28
};
struct NameList { U16 count; };
struct Stamp { char p0[0xc]; S32 frame; };
// Render component of an object
struct Inst {
    U8 b0, flags; U16 h2; char pad4[0xc];
    M4 m;                               // +0x10
    Vec3f center; F32 radius; Vec3f lo; Vec3f hi;   // +0x50
    union { GP(Bounder) bounder; GP(Sphere) sphere; GP(LodSet) lods; };   // +0x78
    char p7c[0x94 - 0x7c];
    GP(Stamp) stamp;                    // +0x94
    char p98[0x108 - 0x98];
    char anim[0x10];                    // +0x108
    GP(void) track;                     // +0x118
    char p11c[0x168 - 0x11c];
    GP(NameList) names;                 // +0x168
    Sphere* Lod(float d)
    {
        if (!(h2 & 4)) return sphere;
        if (!(d >= lods->d0)) return lods->s0;
        if (!(d >= lods->d1)) return lods->s1;
        return lods->s2;
    }
    void Bounds()
    {
        if (flags & 0x20) {
            bounder->Update(this);
        } else {
            Sphere* s = Lod(0.0f);
            if (s) {
                center = m.Transform(s->c);
                lo = Sub(center, radius);
                hi = Add(center, radius);
            }
        }
    }
    void Bounds(float scale)
    {
        if (flags & 0x20) {
            bounder->UpdateScaled(this, scale);
        } else {
            Sphere* s = Lod(0.0f);
            if (s) {
                center = m.Transform(s->c);
                radius = s->r * scale;
                lo = Sub(center, radius);
                hi = Add(center, radius);
            }
        }
    }
};
struct Object {
    char pad[0x30];
    VS8(a) VS8(b) VS1(c)
    virtual void Moved();               // vtable +0x90
};
struct Actor {
    U32 type;
    char p4[0x34 - 4];
    Vec3f pos;                          // +0x34
    char p40[0x80 - 0x40];
    GP(Inst) inst;                      // +0x80
    char p84[0xa0 - 0x84];
    GP(void) shadow;                    // +0xa0
    char pa4[0x36c - 0xa4];
    F32 yaw;                            // +0x36c
    char p370[0x6324 - 0x370];
    U8 partA, partB;                    // +0x6324
    char p6326[4];
    U8 partC;                           // +0x632a
};
struct Scene { char p0[0xa8]; F32 startTime; };
struct Cmd {
    char p0[8];
    GP(Scene) scene;                    // +0x8
    char pc[0x28 - 0xc];
    GP(Actor) obj;                      // +0x28
    char p2c[0x48 - 0x2c];
    F32 animStart;                      // +0x48
    S16 animLast;                       // +0x4c
    char p4e[0x84 - 0x4e];
    Vec3f scale;                        // +0x84
    char p90[0xb8 - 0x90];
    F32 alpha;                          // +0xb8
    char pbc[0xd4 - 0xbc];
    M4 world;                           // +0xd4
    F32 time;                           // +0x114
    char p118[0x130 - 0x118];
    U32 flags;                          // +0x130
    char p134[0x1a0 - 0x134];
    S32 tokInt;                         // +0x1a0
    F32 tokFloat;
    char tok[0x64];                     // +0x1a8
    S32 kind;                           // +0x20c
    S32 f210;                           // +0x210
};
extern "C" {
extern F32 lbl_80406F68;                // pi
extern TypeId kClass_Simple[];            // object type tests
extern TypeId kClass_Avatar[];
extern S32 lbl_803D6A94[];              // frame counter
int fn_80038374(Cmd*, int, int, int);   // read next token of the given kind
int fn_8003A998(Cmd*);
int fn_8003A0A0(Cmd*);
int fn_8003A27C(Cmd*);
int fn_8003A328(Cmd*);
int fn_8003A534(Cmd*, int);
void fn_80038370(Cmd*);
int fn_80038530(Cmd*);
void fn_80039688(Cmd*, float);
void fn_800399C8(Cmd*);
void fn_8026F9B8(Inst*, int);
void fn_8023BD50(Actor*, int, int);
int strcasecmp(const char*, const char*);   // strcmp
const char* AnimationTable__GetById(NameList*, int);
int fn_8023B800(Actor*, int, int, int, int, int);
int fn_802AFEBC(void*);
void fn_802AFF60(void*, U16);
void fn_80275DE0(Inst*);
void fn_80275DD0(Inst*);
void fn_80206BCC(Actor*, float);
void BoneChainSet__ResetAll(void*);
float atan2f(float, float);        // atan2f
}
static inline bool IsType(Actor* o, TypeId* t) { return (o->type & t->mask) == t->value; }
static inline float Max(float a, float b) { if (a > b) return a; return b; }
static inline float Atan2(float y, float x)
{
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (y > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(y, x);
}
static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
static inline float MaxAbs(const Vec3f& v) { return Max(__builtin_fabsf(v.x), Max(__builtin_fabsf(v.y), __builtin_fabsf(v.z))); }

// Per-frame update of a "place object" command (type 2): runs the script commands due by time t,
// then applies the pose in the command (+0xd4 matrix) to the object (+0x28). Returns 0 on a
// script error, 1 otherwise.
extern "C" int fn_80035ED8(Cmd* p, float t)
{
    if (!(p->flags & 0x8000)) {
        p->flags |= 0x8000;
        Actor* o = p->obj;
        if (IsType(o, kClass_Avatar)) {
            fn_8026F9B8(o->inst, 0);
            if (p->flags & 0x400000) fn_8023BD50(o, o->partA, 1);
            if (p->flags & 0x800000) fn_8023BD50(o, o->partB, 1);
            if (p->flags & 0x1000000) fn_8023BD50(o, o->partC, 1);
        }
    }
    Vec3f start = p->obj->pos;
    while (p->time <= t) {
        if (!fn_8003A998(p)) return 0;
        switch (p->kind) {
        case 3: {
            if (!fn_80038374(p, 0x11, -1, -1)) return 0;
            int found = 0;
            int i;
            for (int pass = 1; pass >= 0; pass--) {
                fn_8026F9B8(p->obj->inst, pass);
                if (p->obj->inst->names) {
                    for (i = 0; i < p->obj->inst->names->count; i++) {
                        if (!strcasecmp(p->tok, AnimationTable__GetById(p->obj->inst->names, i))) {
                            found = 1;
                            break;
                        }
                    }
                    if (found) break;
                }
            }
            if (!found) i = -1;
            if (!fn_80038374(p, 0x1e, -1, -1)) return 0;
            if (i != -1) {
                int fl = 0x20;
                if (p->tokInt) fl = 0x60;
                if (IsType(p->obj, kClass_Simple)) fl |= 0x400;
                fn_8023B800(p->obj, i, fl, 0, 0, 0);
                p->flags |= 0x10000000;
                if (fl & 0x40) p->flags |= 0x20000000;
                p->animLast = fn_802AFEBC(p->obj->inst->track) - 1;
                p->animStart = p->time;
                p->animStart += p->scene->startTime;
            }
            break;
        }
        case 5:
            if (!fn_8003A0A0(p)) return 0;
            break;
        case 6:
            if (!fn_8003A27C(p)) return 0;
            break;
        case 8:
            if (!fn_8003A328(p)) return 0;
            break;
        case 10:
            fn_8003A534(p, 0);
            break;
        case 11:
            fn_8003A534(p, 1);
            break;
        default:
            fn_80038370(p);
            return 0;
        }
        if (!fn_80038530(p)) return 0;
    }
    fn_80039688(p, t);
    fn_800399C8(p);
    p->obj->inst->m = p->world;
    if ((p->flags & 0x10) && !p->f210) {
        Inst* inst = p->obj->inst;
        inst->Bounds(MaxAbs(p->scale));
    } else {
        p->obj->inst->Bounds();
    }
    p->obj->pos = p->world.Pos();
    ((Object*)(char*)p->obj)->Moved();
    const Vec3f& sc = p->scale;
    if (sc.x == 0.0f || sc.y == 0.0f || sc.z == 0.0f) fn_80275DE0(p->obj->inst);
    else if (p->flags & 0x20000) fn_80275DD0(p->obj->inst);
    if (IsType(p->obj, kClass_Simple)) fn_80206BCC(p->obj, p->alpha);
    if (IsType(p->obj, kClass_Avatar)) p->obj->yaw = Yaw(p->obj->inst->m.Fwd());
    if ((p->flags & 0x30000000) == 0x10000000) {
        S16 frame = (S16)((t - p->animStart) * 30.0f);
        if (frame < 0) frame = 0;
        if (frame > (U16)p->animLast) frame = p->animLast;
        fn_802AFF60(p->obj->inst->anim, frame);
    }
    if (p->obj->shadow) {
        Vec3f d = p->obj->pos - start;
        if ((d * d).Ref().Sum() > 1.0f) BoneChainSet__ResetAll(p->obj->shadow);
    }
    p->obj->inst->stamp->frame = lbl_803D6A94[0] + 1;
    return 1;
}

#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000,fn_802AB650=0x92600000,fn_802DD678=1 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x9260015c=0x92610000,0x92610000=0x41200000,0x92610004=0,0x92610008=0x41200000,0x92600064=0x3f800000,0x92600068=0,0x9260006c=0,0x92500080=0x92520000,0x92520104=0xffffffff,0x80404F64=0x92400000,0x92600098=0x92700000,0x80405708=0x40 PPC_VRET=0x92800000
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000,fn_802AB650=0x92600000,fn_802DD678=0,fn_802FC184=0 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x9260015c=0x92610000,0x92610000=0x41200000,0x92610004=0,0x92610008=0x41200000,0x92600064=0x3f800000,0x92600068=0,0x9260006c=0,0x92500080=0x92520000,0x92520104=0xffffffff,0x80404F64=0x92400000,0x92600098=0x92700000,0x80405708=0 PPC_VRET=0x92800000
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000,fn_802AB650=0x92600000,fn_802DD678=0,fn_802FC184=0xffffffff PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x9260015c=0x92610000,0x92610000=0x41200000,0x92610004=0,0x92610008=0x41200000,0x92600064=0x3f800000,0x92600068=0,0x9260006c=0,0x92500080=0x92520000,0x92520104=0xffffffff,0x80404F64=0x92400000,0x92600098=0
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000,fn_802AB650=0x92600000,fn_802DD678=1 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x9260015c=0x92610000,0x92610000=0x41200000,0x92610004=0,0x92610008=0x41200000,0x92600064=0x3f800000,0x92600068=0,0x9260006c=0,0x92500080=0x92520000,0x92520104=0xffffffff,0x80404F64=0x92400000,0x92600098=0,0x92610000=0,0x92610008=0,0x92600064=0
#include "math/vec.h"
struct Actor;
struct Mount {
    virtual void Rider_pad0();
    virtual void Rider_pad1();
    virtual void Rider_pad2();
    virtual void Rider_pad3();
    virtual void Rider_pad4();
    virtual Actor* Rider();
};
struct Model { char p0[0x104]; U32 flags; };
struct Actor {
    char p0[0x28];
    GP(Actor) f28;
    char p2C[8];
    Vec3f pos;
    char p40[0x64 - 0x40];
    Vec3f vel;
    char p70[0x80 - 0x70];
    GP(Model) model;
    char p84[0x98 - 0x84];
    GP(Mount) mount;
    char p9C[0x10c - 0x9c];
    U32 flags;
    char p110[0x15c - 0x110];
    GP(Vec3f) center;
    char p160[0x374 - 0x160];
    GP(Mount) f374;
    GP(Actor) f378;
    char p37C[0x534 - 0x37c];
    F32 gravity;
    char path[4];
};
struct Script { char p0[0xc8]; GP(Actor) self; };
struct Game { char p0[0x38fc]; GP(void) splash; };
struct Hit { Vec3f pos, normal; GP(char) surface; };
struct Segment { Vec3f a, b; Segment(const Vec3f& x, const Vec3f& y) : a(x), b(y) {} };
extern "C" {
extern F32 lbl_80406F68;   // pi
extern U32 lbl_80405708;
extern GP(void) lbl_80405948;
extern GP(void) lbl_804060DC;
extern GP(Game) lbl_80404F64;
Actor* fn_802AB650(void*, void*);
void fn_802AB5A4(void*, void*, float);
float fn_8018C24C(float, float);
float fn_8018D424(float);
float fn_8018D25C(float);
void fn_801B64C4(void*, Vec3f*, Vec3f*, float);    // trajectory solver
void fn_80205680(void*, float);                     // set yaw
void fn_80205600(void*, float);                     // set pitch
void fn_8023B958(void*, const char*, unsigned char*);
Vec3f fn_8023BE98(void* actor, int node);
int fn_802DD678(void*, Segment*, Hit*, int);
int fn_802FC184(void*, Segment*, Hit*, int);
void fn_80088880(void*, int, Vec3f*);               // impact effect
}

static inline float Atan2(float y, float x) {
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (!(y <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}
static inline float LenXZ(const Vec3f& d) { return fn_8018CF54(d.x * d.x + d.z * d.z); }
static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
static inline float Pitch(const Vec3f& v) { float y = v.y; return -Atan2(y, LenXZ(v)); }

// Script: leap the caller at target arg0 (leading it by its velocity), at 30 degrees and speed
// 10; mount it, and spawn an impact effect where the leap hits. Returns the launch node height.
extern "C" void fn_8000A9AC(Script* a, void* b) {
    Actor* o = fn_802AB650(a, b);
    Actor* self = a->self;
    Vec3f tp(o->center->x, o->center->y, o->center->z);
    tp += o->vel * 0.5f * (LenXZ(tp - self->pos) * 0.1f);
    Vec3f d = tp - self->pos;
    Vec3f& rd = d;
    rd.y = 0.0f;
    d.Normalize();
    float pitch = 0.52359873f;
    d *= fn_8018D25C(pitch) * 10.0f;
    d.y = fn_8018D424(pitch) * 10.0f;
    self->vel = d;
    fn_801B64C4(self->path, &self->pos, &self->vel, self->gravity);
    fn_80205680(self, Yaw(self->vel));
    fn_80205600(self, Pitch(self->vel));

    self->f374 = o->mount;
    if (self->f374) {
        self->f28 = self->f374->Rider();
        self->f378 = self->f374->Rider();
        if (lbl_80405708) self->f378->flags |= lbl_80405708;
    } else {
        self->f28 = 0;
        self->f378 = 0;
    }
    self->model->flags &= ~0x40;

    unsigned char node;
    fn_8023B958(self, "nose", &node);
    Vec3f np = fn_8023BE98(self, node);
    Hit hit;
    Segment s(np, self->pos);
    s.a += s.a - s.b;
    if (fn_802DD678(lbl_80405948, &s, &hit, 0) || fn_802FC184(lbl_804060DC, &s, &hit, 0) != -1)
        fn_80088880(lbl_80404F64->splash, 0, &hit.pos);
    fn_802AB5A4(a, b, np.y);
}

#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" float lbl_80345A1C[];
#define VEC_ONE lbl_80345A1C[0]
#include "math/vec.h"
extern "C" {
extern float lbl_80345A10[], lbl_80345A14[], lbl_80345A18[], lbl_80345A20[], lbl_80345A24[];
extern F32 lbl_80406F68;
extern U32 lbl_80405708;
extern char lbl_80345A08[];
extern GP(void) lbl_80405948;
extern GP(void) lbl_804060DC;
extern GP(char) lbl_80404F64;
char* fn_802AB650(void*, void*);
void fn_802AB5A4(void*, void*, float);
float fn_8018C24C(float, float);
float fn_8018D424(float);
float fn_8018D25C(float);
void fn_801B64C4(void*, Vec3f*, Vec3f*, float);    // trajectory solver
void fn_80205680(void*, float);                     // set yaw
void fn_80205600(void*, float);                     // set pitch
void fn_8023B958(void*, const char*, unsigned char*);
Vec3f fn_8023BE98(void* actor, int node);
struct Segment;
int fn_802DD678(void*, Segment*, Vec3f*, int);   // in a2=6f
int fn_802FC184(void*, Segment*, Vec3f*, int);   // in a2=6f
void fn_80088880(void*, int, Vec3f*);               // impact effect
}
struct Segment { Vec3f a, b; };
struct Mount {
    virtual void Rider_pad0();
    virtual void Rider_pad1();
    virtual void Rider_pad2();
    virtual void Rider_pad3();
    virtual void Rider_pad4();
    virtual char* Rider();
};

static inline float Atan2(float y, float x) {
    float z = lbl_80345A18[0];
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * lbl_80345A10[0];
        return -lbl_80406F68 * lbl_80345A10[0];
    }
    return fn_8018C24C(y, x);
}

static inline float DistXZ(const Vec3f& a, const Vec3f& b) { Vec3f d = a - b; return fn_8018CF54(d.x * d.x + d.z * d.z); }

// Script: leap the caller at target arg0 (leading it by its velocity), at 30 degrees and speed
// 10; mount it, and spawn an impact effect where the leap hits. Returns the launch node height.
extern "C" void fn_8000A9AC(char* a, void* b) {
    char* o = fn_802AB650(a, b);
    char* self = F(char*, a, 0xc8);
    Vec3f* t = F(Vec3f*, o, 0x15c);
    Vec3f tp(t->x, t->y, t->z);
    Vec3f d;
    Vec3f lead = F(Vec3f, o, 0x64) * lbl_80345A10[0];
    tp += lead * (DistXZ(tp, F(Vec3f, self, 0x34)) * lbl_80345A14[0]);
    d = tp - F(Vec3f, self, 0x34);
    d.y = lbl_80345A18[0];
    d.Normalize();
    float pitch = lbl_80345A20[0];
    float speed = lbl_80345A24[0];
    d *= fn_8018D25C(pitch) * speed;
    d.y = fn_8018D424(pitch) * speed;
    Vec3f& vel = F(Vec3f, self, 0x64);
    vel = d;
    fn_801B64C4(self + 0x538, &F(Vec3f, self, 0x34), &vel, F(float, self, 0x534));
    fn_80205680(self, Atan2(vel.x, vel.z));
    fn_80205600(self, -Atan2(vel.y, fn_8018CF54(vel.x * vel.x + vel.z * vel.z)));

    Mount* m = F(Mount*, o, 0x98);
    F(Mount*, self, 0x374) = m;
    if (m) {
        F(char*, self, 0x28) = m->Rider();
        char* r = F(Mount*, self, 0x374)->Rider();
        unsigned fl = lbl_80405708;
        F(char*, self, 0x378) = r;
        if (fl) F(unsigned, r, 0x10c) |= fl;
    } else {
        F(char*, self, 0x28) = 0;
        F(char*, self, 0x378) = 0;
    }
    F(unsigned, F(char*, self, 0x80), 0x104) &= ~0x40;

    unsigned char node;
    fn_8023B958(self, lbl_80345A08, &node);
    Vec3f np = fn_8023BE98(self, node);
    Segment s;
    Vec3f hit;
    s.a = np;
    s.b = F(Vec3f, self, 0x34);
    s.a += s.a - s.b;
    if (fn_802DD678(lbl_80405948, &s, &hit, 0) || fn_802FC184(lbl_804060DC, &s, &hit, 0) != -1)
        fn_80088880(F(void*, lbl_80404F64, 0x38fc), 0, &hit);
    fn_802AB5A4(a, b, np.y);
}
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000,fn_802AB650=0x92600000,fn_802DD678=1 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x9260015c=0x92610000,0x92610000=0x41200000,0x92610004=0,0x92610008=0x41200000,0x92600064=0x3f800000,0x92600068=0,0x9260006c=0,0x92500080=0x92520000,0x92520104=0xffffffff,0x80404F64=0x92400000,0x92600098=0x92700000,0x80405708=0x40 PPC_VRET=0x92800000
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000,fn_802AB650=0x92600000,fn_802DD678=0,fn_802FC184=0 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x9260015c=0x92610000,0x92610000=0x41200000,0x92610004=0,0x92610008=0x41200000,0x92600064=0x3f800000,0x92600068=0,0x9260006c=0,0x92500080=0x92520000,0x92520104=0xffffffff,0x80404F64=0x92400000,0x92600098=0x92700000,0x80405708=0 PPC_VRET=0x92800000
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000,fn_802AB650=0x92600000,fn_802DD678=0,fn_802FC184=0xffffffff PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x9260015c=0x92610000,0x92610000=0x41200000,0x92610004=0,0x92610008=0x41200000,0x92600064=0x3f800000,0x92600068=0,0x9260006c=0,0x92500080=0x92520000,0x92520104=0xffffffff,0x80404F64=0x92400000,0x92600098=0
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000,fn_802AB650=0x92600000,fn_802DD678=1 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x9260015c=0x92610000,0x92610000=0x41200000,0x92610004=0,0x92610008=0x41200000,0x92600064=0x3f800000,0x92600068=0,0x9260006c=0,0x92500080=0x92520000,0x92520104=0xffffffff,0x80404F64=0x92400000,0x92600098=0,0x92610000=0,0x92610008=0,0x92600064=0

// ppcdiff-run: PPC_VRET=0x92700000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000,f1=0.0 PPC_POKE=a1+0x11c=0x92600000,a1+0=0x92610000,0x9270000c=3,0x92700008=0x92710000,0x92710028=0x92720000,0x92710084=0x92721000,0x927100e0=0x92722000
// ppcdiff-run: PPC_VRET=0x92700000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000,f1=0.0 PPC_POKE=a1+0x11c=0x92600000,a1+0=0x92610000,0x9270000c=1,0x92700008=0x92710000,0x92710028=0x92720000,0x92710084=0x92721000,0x927100e0=0x92722000
// ppcdiff-run: PPC_VRET=0x92700000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000,f1=0.01 PPC_POKE=a1+0x11c=0x92600000,a1+0=0x92610000,0x9270000c=0,0x92700008=0x92710000,0x92710028=0x92720000,0x92710084=0x92721000,0x927100e0=0x92722000
// ppcdiff-run: PPC_VRET=0x92700000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000,f1=1.5 PPC_POKE=a1+0x11c=0x92600000,a1+0=0x92610000,0x9270000c=0,0x92700008=0x92710000,0x92710028=0x92720000,0x92710084=0x92721000,0x927100e0=0x92722000
// ppcdiff-run: PPC_VRET=0x92700000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000,f1=1.5 PPC_POKE=a1+0x11c=0x92600000,a1+0=0x92610000,0x9270000c=1,0x92700008=0x92710000,0x92710028=0x92720000,0x92710084=0x92721000,0x927100e0=0x92722000
// ppcdiff-run: PPC_VRET=0 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000,f1=0.0 PPC_POKE=a1+0x11c=0x92600000,a1+0=0x92610000,0x9270000c=3,0x92700008=0x92710000,0x92710028=0x92720000,0x92710084=0x92721000,0x927100e0=0x92722000
// ppcdiff-run: PPC_VRET=0x92700000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000,f1=0.01 PPC_POKE=a1+0x11c=0x92600000,a1+0=0x92610000,0x9270000c=0,0x92700008=0x92710000,0x92710028=0x92720000,0x92710084=0x92721000,0x927100e0=0x92722000
// ppcdiff-run: PPC_VRET=0x92700000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000,f1=0.01 PPC_POKE=a1+0x11c=0x92600000,a1+0=0x92610000,0x9270000c=0,0x92700008=0x92710000,0x92710028=0x92720000,0x92710084=0x92721000,0x927100e0=0x92722000
// ppcdiff-run: PPC_VRET=0 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000,f1=0.01 PPC_POKE=a1+0x11c=0x92600000,a1+0=0x92610000,0x9270000c=3,0x92700008=0x92710000,0x92710028=0x92720000,0x92710084=0x92721000,0x927100e0=0x92722000
// ppcdiff-run: PPC_VRET=0 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000,f1=0.0 PPC_POKE=a1+0x11c=0x92600000,a1+0=0x92610000,0x9270000c=1,0x92700008=0x92710000,0x92710028=0x92720000,0x92710084=0x92721000,0x927100e0=0x92722000
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Joint { char p0[0x28]; GP(Vec3f) pos; char p2c[0x5c - 0x2c]; };
struct Parts { char p0[8]; GP(Joint) joints; U32 count; };
struct Entity {
    char pad[0x30];
    VS8(a) VS8(b) VS1(c)
    virtual void Moved();                // slot 17
    VS8(d) VS8(e) VS2(f)
    virtual Parts* GetParts();           // slot 36
};
struct Body : Entity {
    Vec3f pos;                           // +0x34
    char p40[0x64 - 0x40];
    Vec3f vel;                           // +0x64
};
struct Tuning { char p0[0x94]; F32 keep; };
struct Bouncer { GP(Tuning) tuning; char p4[0x11c - 4]; GP(Body) body; };
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline Vec3f Sub(Vec3f& a, const Vec3f& b) { Vec3f t = a - b; a = t; return t; }   // operator-=, by value like operator+=
static inline float Min(float a, float b) { if (!(a >= b)) return a; return b; }
static inline float Max(float a, float b) { if (!(a <= b)) return a; return b; }
// Contact response of a constraint f(c, point, normal, depth): remove the velocity component along the normal from
// the body (c+0x11c), restore part of the lost speed (factor at c+0 -> +0x94), push the body out along the normal by
// the depth plus a clamped margin (5% of depth, 0.001..0.1), and move the attached points (body vcall 36) with it.
extern "C" void fn_800DD944(Bouncer* c, Vec3f* point, Vec3f* nrm, float depth)
{
    float dot = Dot(*nrm, c->body->vel);
    Vec3f along = *nrm * dot;
    float before = c->body->vel.Length();
    Sub(c->body->vel, *nrm * dot);
    Vec3f v = c->body->vel;
    float speed = (v.Length() - before) * c->tuning->keep + before;
    v.Normalize();
    c->body->vel = v * speed;
    depth += Max(Min(depth * 0.05f, 0.1f), 0.001f); Vec3f push = *nrm * depth;
    c->body->pos += push;
    c->body->Moved();
    Parts* p = c->body->GetParts();
    if (p) {
        for (U32 i = 0; i < p->count; i++) *p->joints[i].pos += push;
    }
}

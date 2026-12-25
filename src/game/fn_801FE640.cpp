// ppcdiff: vfill=3
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92000000,f1=0.016 PPC_POKE=0x9200008c=0,0x9200002c=0x41a00000,0x92000034=0x3f4ccccd,0x9200001c=0x40000000,0x92000004=0x92100000,0x92000038=0x00000000,0x9200003c=0x00000000,0x92000040=0x3f800000,0x92000044=0x40a00000,0x92000048=0x00000000,0x9200004c=0x40a00000
// ppcdiff-run: PPC_VRET=1 PPC_SANE=1 PPC_ARGS=a1=0x92000000,f1=0.5 PPC_POKE=0x9200008c=0,0x9200002c=0x41a00000,0x92000034=0x3f4ccccd,0x9200001c=0x40000000,0x92000004=0x92100000,0x92000038=0x00000000,0x9200003c=0x00000000,0x92000040=0x3f800000,0x92000044=0x40a00000,0x92000048=0x00000000,0x9200004c=0x40a00000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92000000,f1=0.016 PPC_POKE=0x9200008c=0,0x9200002c=0x41700000,0x92000034=0x3f4ccccd,0x9200001c=0x40000000,0x92000004=0x92100000,0x92000038=0x3f800000,0x9200003c=0x00000000,0x92000040=0x00000000,0x92000044=0x42c80000,0x92000048=0x40400000,0x9200004c=0x3f800000
// ppcdiff-run: PPC_VRET=1 PPC_SANE=1 PPC_ARGS=a1=0x92000000,f1=0.5 PPC_POKE=0x9200008c=0,0x9200002c=0x41700000,0x92000034=0x3f4ccccd,0x9200001c=0x40000000,0x92000004=0x92100000,0x92000038=0x3f800000,0x9200003c=0x00000000,0x92000040=0x00000000,0x92000044=0x42c80000,0x92000048=0x40400000,0x9200004c=0x3f800000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92000000,f1=0.016 PPC_POKE=0x9200008c=0,0x9200002c=0x41f00000,0x92000034=0x3f4ccccd,0x9200001c=0x40000000,0x92000004=0x92100000,0x92000038=0x3f19999a,0x9200003c=0x00000000,0x92000040=0x3f4ccccd,0x92000044=0x3dcccccd,0x92000048=0x00000000,0x9200004c=0x3dcccccd
// ppcdiff-run: PPC_VRET=1 PPC_SANE=1 PPC_ARGS=a1=0x92000000,f1=0.5 PPC_POKE=0x9200008c=0,0x9200002c=0x41f00000,0x92000034=0x3f4ccccd,0x9200001c=0x40000000,0x92000004=0x92100000,0x92000038=0x3f19999a,0x9200003c=0x00000000,0x92000040=0x3f4ccccd,0x92000044=0x3dcccccd,0x92000048=0x00000000,0x9200004c=0x3dcccccd
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200008c=0,0x9200002c=0x40a00000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200008c=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
struct Curve { char pad[0x14]; VS1(a) virtual Vec3f Pos(float t); virtual Vec3f Dir(float t); };   // slots 1, 2
struct Mover {
    char pad[4];
    GP(Curve) curve;
    char pad8[0x1c - 8];
    F32 t;
    char pad20[4];
    F32 top, target, speed, rate, decel;
    Vec3f dir, pos;
    char pad50[0x8c - 0x50];
    S32 constant;
};
extern "C" float fn_8018BDD4(float);   // acosf
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline float ACos(float c)
{
    if (!(c >= -1.0f)) c = -1.0f;
    if (!(c <= 1.0f)) c = 1.0f;
    return fn_8018BDD4(c);
}
struct Seg { Vec3f a, b; };
static inline float Dist(const Vec3f& a, const Vec3f& b) { Vec3f d = b.Ref() - a; return d.Ref().Length(); }
// Turn test: 1 when the bend over the next step is wide enough (distance over angle) for the lateral grip at this speed.
extern "C" int fn_801FE640(Mover* o, float dt)
{
    if (o->constant || o->speed < 13.41f) return 1;
    Vec3f dir, newDir, pos, newPos;
    Seg seg;
    float stop = o->speed * o->speed / (o->decel * 9.8f);
    Zero(dir);
    dir = o->dir;
    pos = o->pos;
    float lim = stop * dt;
    float t = dt * o->speed + o->t;
    newPos = o->curve->Pos(t);
    newDir = o->curve->Dir(t);
    seg.a = newPos;
    seg.b = pos;
    float dot = Dot(newDir, dir);
    if (dot > 1.0f) dot = 1.0f;
    else if (dot < -1.0f) dot = -1.0f;
    float ang = ACos(dot);
    return Dist(seg.a, seg.b) / ang >= lim;
}

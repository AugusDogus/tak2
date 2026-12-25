#include "port/types.h"
#include "math/vec.h"
// ppcdiff-run: PPC_POKE=a1+0x88=0x40c00000,a1+0x84=0x41200000,a1+0x8=0,a1+0x38=100,a1+0x3c=3
// ppcdiff-run: PPC_POKE=a1+0x8=0,a1+0x38=100,a1+0x3c=3
struct Rec { Vec3f p; Vec3f d; Vec3f n; F32 u; F32 t; S32 v2c; };
struct Strip { char a[8]; U16 flags; char b[0x34 - 0xa]; GP(Rec) recs; S32 cap; S32 cur; char c[0x84 - 0x40]; F32 fullDist; F32 dist; };
extern "C" Vec3f fn_802A49D8(Rec*, Vec3f*);
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
// Fills the ribbon between two points with a cubic curve; b is written again behind the new points.
extern "C" void fn_802A3FD0(Strip* o, Rec* a, Rec* b)
{
    if (o->flags & 0x100) return;
    if (a->t <= 0.0f) return;
    float seg = 0.1f;
    if (!(o->dist <= 5.0f)) seg += (o->dist - 5.0f) / (o->fullDist - 5.0f) * 5.0f;
    float d2 = LenSq((b->p - a->p).Ref());
    if (d2 <= seg * seg) return;
    Vec3f ta = fn_802A49D8(a, &b->p);
    Vec3f tb = fn_802A49D8(b, &a->p);
    float len = fn_8018CF54(d2);
    int n = (int)(len / seg);
    float k = len * 0.25f;
    ta *= k;
    tb *= k;
    Vec3f p1 = a->p + ta;
    Vec3f p2 = b->p + tb;
    if (n > o->cap - 2) n = o->cap - 2;
    float step = 1.0f / (float)(n + 1);
    Vec3f dd = (b->d - a->d) * step;
    float du = (b->u - a->u) * step;
    float dt = (b->t - a->t) * step;
    Rec last = *b;
    float t = step;
    Vec3f dir = a->d + dd;
    float u = a->u + du;
    float time = a->t + dt;
    for (int i = 0; i < n; i++) {
        Rec* r = &o->recs[o->cur];
        r->d = dir;
        float inv = 1.0f / r->d.Length();
        r->d *= inv;
        r->u = u;
        r->t = time;
        r->n.x = 3.39e38f;
        float s = 1.0f - t;
        float b0 = s * s * s; float t3 = t * 3.0f; float b1 = s * s * t3; float t23 = t * t * 3.0f; float b2 = s * t23; float b3 = t * t * t;
        r->p = a->p * b0;
        r->p += p1 * b1;
        r->p += p2 * b2;
        r->p += last.p * b3;
        t += step;
        dir += dd;
        u += du;
        time += dt;
        o->cur++;
        if (o->cur >= o->cap) o->cur = 0;
    }
    o->recs[o->cur] = last;
}

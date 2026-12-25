#include "port/types.h"
// Curve key: (time, value) point followed by two (time, value) control points; the next key's
// point ends the segment.
struct Key { F32 t0, v0, t1, v1, t2, v2; };
struct Curve {
    char pad[0x10];
    S32 n;                               // +0x10 last key index
    F32 tmin, tmax;                    // +0x14
    Key keys[1];                         // +0x1c
};
// Curve reader: cached segment, its time at u = 0, 1/9, ..., 1, and the current table slot.
struct CurveReader {
    GP(Curve) c;
    GP(Key) seg;                            // +0x4
    F32 tab[10];                       // +0x8
    S32 idx;                             // +0x30
    S32 valid;                           // +0x34
    Key* Nxt() { return seg + 1; }
};
// Cubic Bernstein weights and the Bezier value for end points p0, p3 and control points p1, p2.
static inline float Mul3(float a) { return a * 3.0f; }
static inline float B0(float u) { float w = 1.0f - u; return w * w * w; }
static inline float B1(float u) { float w = 1.0f - u; return w * w * Mul3(u); }
static inline float B2(float u) { float w = 1.0f - u; return w * Mul3(u * u); }
static inline float B3(float u) { return u * u * u; }
static inline float Bezier(float u, float p0, float p1, float p2, float p3)
{
    return B0(u) * p0 + B1(u) * p1 + B2(u) * p2 + B3(u) * p3;
}
// Value of the curve at time t: clamped outside [tmin, tmax]; inside, the Bezier segment's time
// function is inverted through a 10-sample table, and the value Bezier is evaluated there.
extern "C" float fn_801C6F94(CurveReader* r, float t)
{
    Curve* c = r->c;
    if (!(t > c->tmin)) return c->keys[0].v0;
    if (!(t < c->tmax)) {
        Key* k = &c->keys[c->n];
        return k->v0;
    }
    if (!(t >= r->seg->t0)) {
        r->seg = c->keys;
        r->valid = 0;
    }
    while (t > r->Nxt()->t0) {
        r->seg++;
        r->valid = 0;
    }
    if (!r->valid) {
        float du = 1.0f / 9.0f;
        float u = du;
        r->tab[0] = r->seg->t0;
        r->tab[9] = r->seg[1].t0;
        for (int i = 1; i < 9; i++) {
            Key* s = r->seg;
            r->tab[i] = Bezier(u, s->t0, s->t1, s->t2, s[1].t0);
            u += 1.0f / 9.0f;
        }
        r->valid = 1;
        r->idx = 0;
    }
    while (t > r->tab[r->idx + 1]) r->idx++;
    int i = r->idx;
    float frac = (t - r->tab[i]) / (r->tab[i + 1] - r->tab[i]);
    float u = (float)i * (1.0f / 9.0f) + frac * (1.0f / 9.0f);
    Key* s = r->seg;
    return Bezier(u, s->v0, s->v1, s->v2, s[1].v0);
}

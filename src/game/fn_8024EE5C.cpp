#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+8=3
// ppcdiff-run: PPC_POKE=a1+8=3 PPC_ARGS=a3=0
// ppcdiff-run: PPC_POKE=a1+8=4 PPC_ARGS=a3=3
// ppcdiff-run: PPC_POKE=a1+8=5 PPC_ARGS=a3=2 PPC_FEWVALS=3
#include "math/vec.h"
extern "C" S32 lbl_80407058, lbl_80407054;
static inline Vec3f operator-=(Vec3f& a, const Vec3f& b) { Vec3f t = a - b; a = t; return t; }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline float Abs(float x) { return __builtin_fabsf(x); }
// One link of the chain: scene node, local rotation, position.
struct Link { S32 node; Mtx33 rot; Vec3f pos; };
// Simulation state of a link.
struct State { F32 length; S32 flags; char p8[0x58 - 8]; F32 invMass; char p5c[0x6c - 0x5c]; };
struct Chain {
    char p0[8];
    S32 count;            // 0x08
    GP(Link) links;       // 0x0c
    S32 view;             // 0x10
    F32 f14;
    F32 scale;            // 0x18
    char p1c[0x3c - 0x1c];
    GP(State) states;     // 0x3c
    int Pinned(int i) const {
        int r = 0;
        if (!(states[i].flags & lbl_80407058) && (states[i].flags & lbl_80407054)) r = 1;
        return r;
    }
};
// Bends the chain so that it passes through point p near link i, then restores the length of the links from
// *low on. Returns 0 when p lies beyond an end of the chain; *low is the first link that moved.
extern "C" int fn_8024EE5C(Chain* c, Vec3f* p, int i, S32* low)
{
    Vec3f toA, toB, segA, segB;
    float ta, tb;
    if (i == 0 || c->Pinned(i - 1)) {
        ta = 1.0f;
    } else {
        toA = *p - c->links[i - 1].pos;
        segA = c->links[i].pos - c->links[i - 1].pos;
        ta = Dot(toA, segA) / Dot(segA, segA) - 0.5f;
        if (i == c->count - 1 && ta > 0.5f) return 0;
    }
    if (i == c->count - 1 || c->Pinned(i + 1)) {
        tb = -1.0f;
    } else {
        toB = *p - c->links[i].pos;
        segB = c->links[i + 1].pos - c->links[i].pos;
        tb = Dot(toB, segB) / Dot(segB, segB) - 0.5f;
        if (i == 0 && tb < -0.5f) return 0;
    }
    float da = Abs(ta);
    float db = Abs(tb);
    if (da > 0.5f && db > 0.5f) {
        c->links[i].pos = *p;
    } else {
        Vec3f d;
        float k;
        if (da < db) {
            k = ta - 0.5f;
            d = toA * (ta * 2.0f) - segA * (k * 2.0f * (ta + 1.0f));
            i--;
        } else {
            k = tb - 0.5f;
            d = toB * (tb * 2.0f) - segB * (k * 2.0f * (tb + 1.0f));
        }
        c->links[i + 1].pos = *p - d * k;
        c->links[i].pos = c->links[i + 1].pos - d;
    }
    if (i < *low) *low = i;
    if (*low <= 0) *low = 1;
    float scale = c->scale * c->scale;
    for (int j = *low; j < c->count; j++) {
        Vec3f d;
        d = c->links[j].pos - c->links[j - 1].pos;
        float sq = Dot(d, d);
        float rest = scale * c->states[j].length;
        float a = (sq + rest) * (c->states[j - 1].invMass + c->states[j].invMass);
        sq = sq - rest;
        if (!IsZero(a, sq)) {
            sq /= a;
            d *= sq;
            c->links[j - 1].pos += d * c->states[j - 1].invMass;
            c->links[j].pos -= d * c->states[j].invMass;
        }
    }
    (*low)--;
    return 1;
}

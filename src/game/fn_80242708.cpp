#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0
#include "math/vec.h"
// One link of the chain: scene node, local rotation, position.
struct Link { GP(char) node; Mtx33 rot; Vec3f pos; };
struct Chain {
    char p0[8];
    S32 count;            // 0x08
    GP(Link) links;       // 0x0c
};
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
extern "C" float fn_802423F0(Chain*, Vec3f*, Vec3f*, S32*, F32*);
// Nearest point of the chain to p, starting at the link *seg of the last search: first the segment [*seg - 1, *seg],
// then forward while the point lies beyond the start of the segment and gets nearer, then backward. Returns the squared
// distance; *out is the point, *seg the link at the end of its segment, *t the parameter. Searches all links with
// fn_802423F0 if *seg is not a link of the chain.
extern "C" float fn_80242708(Chain* self, Vec3f* p, Vec3f* out, S32* seg, F32* t)
{
    if (*seg < 0 || *seg >= self->count) return fn_802423F0(self, p, out, seg, t);
    int cur = *seg;
    if (cur == 0) cur = 1;
    int prev = cur - 1;
    Vec3f d = *p - self->links[prev].pos;
    Vec3f e = self->links[cur].pos - self->links[prev].pos;
    float best;
    float dot = Dot(d, e);
    if (!(dot > 0.0f)) {
        *t = 0.0f;
        best = LenSq(d);
        *out = self->links[prev].pos;
    } else {
        *t = dot / LenSq(e);
        if (!(*t <= 1.0f)) *t = 1.0f;
        best = LenSq(d) - *t * dot;
        *out = self->links[prev].pos + e * *t;
    }
    int i;
    for (i = cur + 1; i < self->count; i++) {
        prev = i - 1;
        d = *p - self->links[prev].pos;
        e = self->links[i].pos - self->links[prev].pos;
        dot = Dot(d, e);
        if (dot <= 0.0f) break;
        float u = dot / LenSq(e);
        if (!(u <= 1.0f)) u = 1.0f;
        float dist = LenSq(d) - u * dot;
        if (dist >= best) break;
        *seg = i;
        *t = u;
        *out = self->links[prev].pos + e * u;
        best = dist;
    }
    for (i = cur - 1; i > 0; i--) {
        prev = i - 1;
        d = *p - self->links[prev].pos;
        e = self->links[i].pos - self->links[prev].pos;
        dot = Dot(d, e);
        if (!(dot > 0.0f)) {
            float dist = LenSq(d);
            if (dist >= best) break;
            *t = 0.0f;
            *out = self->links[prev].pos;
            best = dist;
        } else {
            float len = LenSq(e);
            if (dot > len) break;
            float u = dot / len;
            float dist = LenSq(d) - u * dot;
            if (dist >= best) break;
            *seg = i;
            *t = u;
            *out = self->links[prev].pos + e * u;
            best = dist;
        }
    }
    return best;
}

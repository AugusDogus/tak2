#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+8=2
// ppcdiff-run: PPC_POKE=a1+8=5
// ppcdiff-plain: off unbounded segment count (random n loops for minutes)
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
// Nearest point of the chain to p, searched over all links. Returns the squared distance (callers compare it with a
// squared radius: fn_802005CC); *out is the point, *seg the link at the end of its segment, *t the parameter.
extern "C" float fn_802423F0(Chain* self, Vec3f* p, Vec3f* out, S32* seg, F32* t)
{
    *seg = self->count - 1;
    *t = 1.0f;
    *out = self->links[*seg].pos;
    float best = LenSq(*p - *out);
    for (int i = 1; i < self->count; i++) {
        int prev = i - 1;
        Vec3f d = *p - self->links[prev].pos;
        Vec3f e = self->links[i].pos - self->links[prev].pos;
        float dot = Dot(d, e);
        if (!(dot > 0.0f)) {
            if (*seg != prev) {
                float dist = LenSq(d);
                if (!(dist >= best)) {
                    *seg = i;
                    *t = 0.0f;
                    *out = self->links[prev].pos;
                    best = dist;
                }
            }
        } else {
            float len = LenSq(e);
            if (!(dot >= len)) {
                float u = dot / len;
                float dist = LenSq(d) - u * dot;
                if (!(dist >= best)) {
                    *seg = i;
                    *t = u;
                    *out = self->links[prev].pos + e * u;
                    best = dist;
                }
            }
        }
    }
    return best;
}

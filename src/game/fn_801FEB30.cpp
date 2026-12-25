// ppcdiff-run: PPC_POKE=a1+0x10=0x91400000,a1+0x14=0x91410000,0x91400018=3,0x91410018=2,0x9140001c=0x91420000,0x91400058=0x91430000
// ppcdiff: vfill=3
// ppcdiff-plain: off raw-bit inputs give random point counts (step limit) and ~1e16 floats whose byte-wise stores differ by an ulp (fused/unfused); the steered run uses small counts
#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
struct Path;
struct Mover;
extern "C" {
extern S32 lbl_80405F88[2];                 // random seed
float fn_8026CE3C(Path*, int);              // distance of point i
float fn_8026BB1C(Path*);                   // length
float fn_801CDFCC(void*, float, float);     // random float
void fn_801FF6BC(Mover*, Vec3f*, int, int);
void fn_8026E8F4(Path*);
}
struct Curve { char pad[0x14]; VS1(a) virtual Vec3f Pos(float t); virtual Vec3f Dir(float t); };   // slots 1, 2
struct Path : Curve {
    S32 count;
    GP(Vec3f) points;
    char pad20[0x58 - 0x20];
    GP(Vec3f) handles;
    // u is a fraction of the length
    Vec3f PosAt(float u) { return Pos(u * fn_8026BB1C(this)); }
    Vec3f DirAt(float u) { return Dir(u * fn_8026BB1C(this)); }
    Vec3f* Points() const { return points; }
    Vec3f* Handles() const { return handles; }
};
struct Mover {
    char pad[0xc];
    GP(Path) path;
    GP(Path) sides[2];
    F32 blend;
};
static inline float Max(float a, float b) { if (a > b) return a; return b; }
static inline float Min(float a, float b) { if (a < b) return a; return b; }
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
// Builds a random path between the two bounding curves (+0x10, +0x14): the points of the curve with more points are blended
// with the other one, the blend wanders and returns to the start value (+0x18) at the end; then closes the loop smoothly.
extern "C" void fn_801FEB30(Mover* o)
{
    int a = o->sides[0]->count < o->sides[1]->count;
    int b = a ^ 1;
    int n = o->sides[a]->count;
    int total = n * 3 - 2;
    Vec3f* pts = new Vec3f[total];
    float lo = 0.0f;
    float last = o->blend;
    float hi = 0.0f;
    for (int i = 0; i < n; i++) {
        float u = fn_8026CE3C(o->sides[a], i);
        u = u / fn_8026BB1C(o->sides[a]);
        Vec3f p = o->sides[b]->PosAt(u);
        Vec3f dir = o->sides[b]->DirAt(u);
        float t = fn_801CDFCC(lbl_80405F88, Max(0.0f, last - lo), Min(1.0f, last + hi));
        if (n - i <= 4) {
            float k = (float)(n - i) * 0.1f;
            t = Max(t, o->blend - k);
            t = Min(t, o->blend + k);
        }
        last = t;
        hi = t < 0.5f ? 0.15f : 0.1f;
        lo = t > 0.5f ? 0.15f : 0.1f;
        float w = 1.0f - t;
        pts[i * 3] = o->sides[a]->Points()[i] * w + p * t;
        int k = i * 3 - 1;
        if (k > 0) {
            Vec3f d = o->sides[a]->Handles()[i * 2 - 1] - o->sides[a]->points[i];
            Vec3f s = d * w + dir * (t * -d.Length());
            pts[k] = pts[i * 3] + s;
        }
        k = i * 3 + 1;
        if (k < total) {
            Vec3f d = o->sides[a]->Handles()[i * 2] - o->sides[a]->points[i];
            Vec3f s = d * w + dir * (t * d.Length());
            pts[k] = pts[i * 3] + s;
        }
    }
    pts[total - 1] = pts[0];
    float len = (pts[0] - pts[total - 4]).Length() * 0.333f;
    Vec3f d = pts[1] - pts[0];
    NormFast(d);
    d *= len;
    pts[total - 2] = pts[0] - d;
    d = pts[total - 3] - pts[total - 4];
    NormFast(d);
    d *= len;
    pts[total - 3] = pts[total - 4] + d;
    fn_801FF6BC(o, pts, total, 0);
    fn_8026E8F4(o->path);
    delete pts;
}

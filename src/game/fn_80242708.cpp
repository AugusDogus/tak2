#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern float lbl_803808A4[], lbl_803808A8[];   // 0.0f, 1.0f
float fn_802423F0(char*, Vec3f*, Vec3f*, S32*, F32*);
}
static inline Vec3f& Node(char* path, int i) { return F(Vec3f, F(char*, path, 0xc) + i * 0x34, 0x28); }

// Closest point of the polyline path (count +8, 0x34-byte nodes at +0xc, position at node+0x28) to P, searched from the
// segment *seg: first the segment [seg-1, seg], then forward while the point stays beyond the segment start and
// improves, then backward. Returns the squared distance; *seg/*t/out hold the best segment, its parameter and the
// point. Falls back to fn_802423F0 when *seg is outside the path.
extern "C" float fn_80242708(char* path, Vec3f* P, Vec3f* out, S32* seg, F32* t) {
    int k = *seg;
    if (k < 0 || k >= F(int, path, 8)) return fn_802423F0(path, P, out, seg, t);
    if (k == 0) k = 1;
    int back = k - 1;
    float best;
    {
        Vec3f d = *P - Node(path, k - 1);
        Vec3f e = Node(path, k) - Node(path, k - 1);
        float dot = (d * e).Ref().Sum();
        if (!(dot > lbl_803808A4[0])) {
            *t = lbl_803808A4[0];
            best = (d * d).Ref().Sum();
            *out = Node(path, k - 1);
        } else {
            float ee = (e * e).Ref().Sum();
            float tt = dot / ee;
            *t = tt;
            if (!(tt <= lbl_803808A8[0])) *t = lbl_803808A8[0];
            float tc = *t;
            Vec3f s = e * tc;
            Vec3f dd = d * d;
            best = dd.Ref().Sum() - tc * dot;
            Vec3f r = Node(path, k - 1) + s;
            *out = r;
        }
    }
    int i = k + 1;
    if (i < F(int, path, 8)) {
        do {
            Vec3f d = *P - Node(path, i - 1);
            Vec3f e = Node(path, i) - Node(path, i - 1);
            float dot = (d * e).Ref().Sum();
            if (dot <= lbl_803808A4[0]) break;
            float ee = (e * e).Ref().Sum();
            float tt = dot / ee;
            if (!(tt <= lbl_803808A8[0])) tt = lbl_803808A8[0];
            float dist = (d * d).Ref().Sum() - tt * dot;
            if (dist >= best) break;
            *seg = i;
            *t = tt;
            Vec3f s = e * tt;
            best = dist;
            Vec3f r = Node(path, i - 1) + s;
            *out = r;
            i++;
        } while (i < F(int, path, 8));
    }
    int j = back;
    if (j > 0) {
        do {
            Vec3f d = *P - Node(path, j - 1);
            Vec3f e = Node(path, j) - Node(path, j - 1);
            float dot = (d * e).Ref().Sum();
            if (!(dot > lbl_803808A4[0])) {
                float dist = (d * d).Ref().Sum();
                if (dist >= best) return best;
                *t = lbl_803808A4[0];
                best = dist;
                *out = Node(path, j - 1);
            } else {
                float ee = (e * e).Ref().Sum();
                if (dot > ee) return best;
                float tt = dot / ee;
                float dist = (d * d).Ref().Sum() - tt * dot;
                if (dist >= best) return best;
                *seg = j;
                *t = tt;
                Vec3f s = e * tt;
                best = dist;
                Vec3f r = Node(path, j - 1) + s;
                *out = r;
            }
            j--;
        } while (j > 0);
    }
    return best;
}

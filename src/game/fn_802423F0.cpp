#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+8=2
// ppcdiff-run: PPC_POKE=a1+8=5
// ppcdiff-plain: off unbounded segment count (random n loops for minutes)
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_8038089C[], lbl_803808A0[];
}
static inline float Len2(const Vec3f& w)
{
    Vec3f sq(w.x * w.x, w.y * w.y, w.z * w.z);
    return sq.x + sq.y + sq.z;
}
// out a3=3 a4=1 a5=1
// Returns the squared distance to the nearest point (callers compare it with a squared radius: fn_802005CC).
extern "C" float fn_802423F0(char* o, Vec3f* p, Vec3f* out, S32* seg, F32* tp)
{
    int n = F(int, o, 8);
    *seg = n - 1;
    *tp = lbl_8038089C[0];
    *out = *(Vec3f*)(F(char*, o, 0xc) + (n - 1) * 0x34 + 0x28);
    Vec3f d0(p->x - out->x, p->y - out->y, p->z - out->z);
    Vec3f d = d0;
    float best = Len2(d);
    for (int i = 1; i < F(int, o, 8); i++) {
        char* pts = F(char*, o, 0xc);
        Vec3f* a = (Vec3f*)(pts + (i - 1) * 0x34 + 0x28);
        Vec3f* b = (Vec3f*)(pts + i * 0x34 + 0x28);
        Vec3f dd(p->x - a->x, p->y - a->y, p->z - a->z);
        d = dd;
        Vec3f ab(b->x - a->x, b->y - a->y, b->z - a->z);
        Vec3f pr(d.x * ab.x, d.y * ab.y, d.z * ab.z);
        float dot = pr.x + pr.y + pr.z;
        if (!(dot > lbl_803808A0[0])) {
            if (*seg != i - 1) {
                float dist = Len2(d);
                if (!(dist >= best)) {
                    *seg = i;
                    best = dist;
                    *tp = lbl_803808A0[0];
                    *out = *(Vec3f*)(F(char*, o, 0xc) + (i - 1) * 0x34 + 0x28);
                }
            }
        } else {
            float len2 = Len2(ab);
            if (!(dot >= len2)) {
                float u = dot / len2;
                float dist = Len2(d) - u * dot;
                if (!(dist >= best)) {
                    *seg = i;
                    *tp = u;
                    Vec3f sc(ab.x * u, ab.y * u, ab.z * u);
                    best = dist;
                    Vec3f* a2 = (Vec3f*)(F(char*, o, 0xc) + (i - 1) * 0x34 + 0x28);
                    Vec3f q(a2->x + sc.x, a2->y + sc.y, a2->z + sc.z);
                    *out = q;
                }
            }
        }
    }
    return best;
}

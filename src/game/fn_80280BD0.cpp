#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
#include "math/vec.h"
struct Mtx44 {
    F32 m[16];
};
static inline Vec3f operator*(const Vec3f& v, const Mtx44& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[4] + v.z * M.m[8] + M.m[12],
                 v.x * M.m[1] + v.y * M.m[5] + v.z * M.m[9] + M.m[13],
                 v.x * M.m[2] + v.y * M.m[6] + v.z * M.m[10] + M.m[14]);
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline float Z(const Vec3f& v) { return v.z; }
struct Lod {
    S32 pad0;
    S32 count;
    GP(GP(Mtx44)) views;
    F32 dist[3];
    F32 nearSq, farSq, cone;
};
// Detail level of a point: by distance to the nearest view, or 4/5 for seen/not seen by any view.
extern "C" int fn_80280BD0(Lod* o, Vec3f* v, int byDistance)
{
    if (byDistance) {
        float mn = 3.39e38f;
        for (int i = 0; i < o->count; i++) {
            Mtx44* m = o->views[i];
            if (m) {
                Vec3f w = *v * *m;
                float d = LenSq(w);
                if (!(d >= mn))
                    mn = d;
            }
        }
        for (int k = 0; k < 3; k++)
            if (mn < o->dist[k])
                return k;
        return 3;
    }
    for (int i = 0; i < o->count; i++) {
        Mtx44* m = o->views[i];
        if (m) {
            Vec3f w;
            w = *v * *m;
            float d = LenSq(w);
            if (d < o->nearSq || (d < o->farSq && Z(w) > 0.0f && Z(w) * Z(w) / d > o->cone))
                return 4;
        }
    }
    return 5;
}

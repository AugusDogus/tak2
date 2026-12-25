#include "port/types.h"
#include "math/vec.h"
struct Tri { S32 a, b, c; };
struct Edge { S32 a, b; };
extern "C" {
extern Tri lbl_803A80A4[];    // component indices of the 8 corners
extern Edge lbl_803A8104[];   // corner pairs of the 12 edges
void fn_801BDA74(Vec3f*, Vec3f*, int);
}
inline F32* El(Vec3f& v) { return (F32*)&v; }
// Corner i of a box stored as 7 floats.
inline Vec3f Corner(const F32* v, int i)
{
    Vec3f r;
    El(r)[0] = v[lbl_803A80A4[i].a];
    El(r)[1] = v[lbl_803A80A4[i].b];
    El(r)[2] = v[lbl_803A80A4[i].c];
    return r;
}
struct O {
    char pad[4];
    F32 v[7];
    GP(Mtx33) m;
    GP(Vec3f) t;
    void Points(Vec3f* p)
    {
        const Mtx33& M = *m;
        const Vec3f& T = *t;
        const F32* f = v;
        for (unsigned i = 0; i < 8; i++) p[i] = Corner(f, i) * M + T;
    }
};
// Draws the twelve edges of the transformed box.
extern "C" void fn_80229490(O* o, int col)
{
    Vec3f pts[8];
    o->Points(pts);
    for (unsigned i = 0; i < 12; i++) fn_801BDA74(&pts[lbl_803A8104[i].a], &pts[lbl_803A8104[i].b], col);
}

#include "port/types.h"
#include "math/vec.h"
struct Mtx44 { F32 m[16]; };
inline Vec3f operator*(const Vec3f& v, const Mtx44& M) {
    return Vec3f(v.x * M.m[0] + v.y * M.m[4] + v.z * M.m[8] + M.m[12],
                 v.x * M.m[1] + v.y * M.m[5] + v.z * M.m[9] + M.m[13],
                 v.x * M.m[2] + v.y * M.m[6] + v.z * M.m[10] + M.m[14]);
}
struct Tr { char pad[0x10]; Mtx44 m; };
struct V3 : Vec3f { void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; } };
struct Gd { char pad[0x8c]; GP(Tr) tr; char pad2[4]; S32 w, h; };
struct Nd { char pad[0x4c]; Vec3f p; };
extern "C" Nd* fn_80308024(Gd*, int, int);
extern "C" Vec3f fn_802E3480(Gd* g, int x, int y) {
    if (x < 0 || x >= g->w || y < 0 || y >= g->h) {
        V3 z;
        z.Zero();
        return z;
    }
    Nd* n = fn_80308024(g, x, y);
    return n->p * g->tr->m;
}

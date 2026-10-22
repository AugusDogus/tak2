#include "port/types.h"
#include "math/vec.h"
struct Mt { F32 m[16]; };
struct Gd { char pad[0x8c]; GP(char) tr; char pad2[4]; S32 w, h; };
struct Nd { char pad[0x4c]; Vec3f p; };
extern "C" float lbl_8038A088[];
extern "C" Nd* fn_80308024(Gd*, int, int);
extern "C" Vec3f fn_802E3480(Gd* g, int x, int y) {
    if (x < 0 || x >= g->w || y < 0 || y >= g->h) {
        float k = lbl_8038A088[0];
        Vec3f z(k, k, k);
        return z;
    }
    Nd* n = fn_80308024(g, x, y);
    Mt* M = (Mt*)(g->tr + 0x10);
    Vec3f v = n->p;
    return Vec3f(v.x * M->m[0] + v.y * M->m[4] + v.z * M->m[8] + M->m[12],
                 v.x * M->m[1] + v.y * M->m[5] + v.z * M->m[9] + M->m[13],
                 v.x * M->m[2] + v.y * M->m[6] + v.z * M->m[10] + M->m[14]);
}

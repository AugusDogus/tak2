#include "port/types.h"
#include "math/vec.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
struct Color { S32 v; };
struct Emitter { char pad[0xa4]; Color color; };
struct Mgr {
    char pad[0x474];
    GP(Vec3f) verts;
    S32 x478;
    GP(Color) colors;
    char pad480[0x5f0 - 0x480];
    S32 fadeOn;
    F32 fadeNear, fadeFar, fadeScale;
};
extern "C" {
extern Mgr lbl_803D62B4;
extern F32 lbl_803D5FB8[];
void fn_8029618C(Emitter*, Vec3f*, Vec3f*, Vec3f*, int); // out a2=3 a4=3
}
extern "C" int fn_80295FF8(Emitter* o, int a4, S32* pidx, int flag)
{
    if (flag) return 0;
    int idx = *pidx;
    Vec3f* v = &lbl_803D62B4.verts[idx];
    Color* c = &lbl_803D62B4.colors[idx >> 2];
    Vec3f t1, t2;
    fn_8029618C(o, &t1, v, &t2, a4);
    *c = o->color;
    if (lbl_803D62B4.fadeOn) {
        Vec3f mid = (v[0] + v[2]) * 0.5f;
        F32* m = lbl_803D5FB8;
        float d = -(m[2] * mid.x + m[6] * mid.y + m[10] * mid.z + m[14]);
        if (!(d <= lbl_803D62B4.fadeNear)) {
            if (!(d < lbl_803D62B4.fadeFar)) return 0;
            float fade = (d - lbl_803D62B4.fadeNear) * lbl_803D62B4.fadeScale;
            fade = 1.0f - fade * fade;
            U8* a = (U8*)c + 3;
            *a = (int)((float)*a * fade);
        }
    }
    *pidx += 4;
    return 1;
}

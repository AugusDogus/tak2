#include "port/types.h"
#include "math/vec.h"
struct Color { U8 r, g, b, a; };
struct E { S16 x, y, w, h; U16 v; S16 ox, oy; U16 last; };
extern "C" {
extern S32 lbl_803D6FAC[];
int EffectHandle__SelectTextureSet(void* set);
E* fn_802B7F54(int);
int fn_8029FFE4(int);
int fn_802A0024(int);
void fn_802A0274(Vec3f*, int, float, float, float, float);
void fn_802A00A0(Vec2f*, int);
int fn_8029FEEC(int);
int fn_8029F2E4(int, int, int, int, Vec3f*, Vec2f*, Color*, int);
}
extern "C" int fn_802A0348(void* self, int idx, float x0, float y0, float sx, float sy, int a, int b, int col, int alpha)
{
    Vec3f pos[4];
    Vec2f uv[4];
    Color c[4];
    int r;
    EffectHandle__SelectTextureSet(self);
    int n = fn_802B7F54(lbl_803D6FAC[0])[idx].last;
    do {
        for (int i = 0; i < 4; i++) { c[i].r = (col & 0xff0000) >> 16; c[i].g = (col & 0xff00) >> 8; c[i].b = col; c[i].a = alpha; }
        float px = (float)fn_8029FFE4(idx) * sx;
        float py = (float)fn_802A0024(idx) * sy;
        fn_802A0274(pos, idx, x0 + px, y0 + py, sx, sy);
        fn_802A00A0(uv, idx);
        r = fn_8029F2E4(fn_8029FEEC(idx), a, b, 0x100, pos, uv, c, idx);
        idx++;
        n--;
    } while (n >= 0);
    return r;
}

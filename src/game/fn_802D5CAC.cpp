#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int EffectHandle__SelectTextureSet(int);
int EffectHandle__GetInfo(int, int, GP(F32)*, GP(F32)*, GP(U8)*);
int EffectHandle__GetTexBind(int);
int fn_8029F2E4(int, int, int, int, F32*, F32*, U8*, int);
void fn_802D21F8(void*);
}
struct Base {
    char pad[0x198];
    VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS8(h) VS8(i) VS8(j) VS8(k) VS5(l)
    virtual void S93();
};
// The data at the start of the same object.
struct Data {
    char p0[0x14];
    S32 f14;
    char p18[0x168 - 0x18];
    GP(S32) src;
    S32 numSrc;
    GP(S32) tex;
    S32 numTex;
};
extern "C" int fn_802D5CAC(Base* self)
{
    Data* o = (Data*)self;
    self->S93();
    if (!o->src) return 0;
    o->tex = PORT_NEW_ARR(S32, o->numSrc);
    if (!o->tex) return 0;
    o->numTex = o->numSrc;
    EffectHandle__SelectTextureSet(o->f14);
    GP(F32) pos;
    GP(F32) uv;
    GP(U8) colors;
    for (int i = 0; i < o->numTex; i++) {
        EffectHandle__GetInfo(o->src[i], 0, &pos, &uv, &colors);
        o->tex[i] = fn_8029F2E4(EffectHandle__GetTexBind(o->src[i]), 0, 0, 0x200, pos, uv, colors, -1);
        if (o->tex[i]) {
            EffectHandle__GetInfo(o->tex[i], 0, 0, 0, &colors);
            for (int k = 0; k < 4; k++) {
                colors[k * 4] = 0;
                colors[k * 4 + 1] = 0;
                colors[k * 4 + 2] = 0;
                colors[k * 4 + 3] = 0;
            }
        }
    }
    fn_802D21F8(o);
    return 1;
}

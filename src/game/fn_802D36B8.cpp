#include "port/types.h"
#include "game/vtab.h"
struct Ov { char d0[0x50]; F32 f50; F32 f54; F32 f58; F32 f5c; char d[0x138];
    VS8(a) VS8(b) VS8(c) VS7(e)
    virtual void s32(float a, float b, float c, float d);
};
extern "C" { extern F32 lbl_8038539C[]; }
extern "C" void fn_802D36B8(Ov* o, float a, float b, float c, float d, float t)
{
    float u = lbl_8038539C[0] - t;
    o->s32(o->f54 * u + t * a, o->f58 * u + t * b, o->f5c * u + t * c, o->f50 * u + t * d);
}

#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
#include "game/vtab.h"
struct Ob { char pad[0x60]; VS8(a) virtual unsigned S8(); };   // unsigned: the original converts it with the unsigned magic double
struct Fade {
    F32 val, start;
    VS1(a) virtual void Start(float now); virtual float Eval(float t);
    float Get(float now) { return val * Eval(now - start); }
};
struct FadeOut : Fade { F32 fc, len; void SetLen(float l) { len = l; } void Go(float now) { Start(now); } };
struct Self {
    GP(Ob) ob; char pad[0x4c]; S32 mode; FadeOut in, out; S32 f7c, f80;
    float Now() { return (float)ob->S8() * 0.001f; }
};
extern "C" int fn_802602B8(Self* o, float len)
{
    if (o->f80 == 0)
        return 0;
    float v;
    if (o->mode == 0)
        v = o->in.Get(o->Now());
    else if (o->mode == 1)
        v = o->out.Get(o->Now());
    else
        v = 1.0f;
    o->mode = 1;

    o->out.SetLen(len);
    o->out.val = v;
    o->out.Go(o->Now());
    return 1;
}

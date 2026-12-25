#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
#include "game/vtab.h"
struct Ob { char pad[0x60]; VS8(a) virtual unsigned S8(); };   // unsigned: the original converts it with the unsigned magic double
struct Fade {
    F32 val, start;
    VS1(a) virtual void Start(float now); virtual float Eval(float t);
    float Get(float now) { return val * Eval(now - start); }
};
struct FadeOut : Fade { F32 fc, len; };
struct Out { char d[0x28]; VS6(a) virtual void A(float); };
struct Self {
    GP(Ob) ob; char pad[0x44]; F32 f48, f4c; S32 mode; FadeOut in, out; S32 f7c; GP(Out) f80;
    float Now() { return (float)ob->S8() * 0.001f; }
};
extern "C" void fn_80260B6C(Self* o)
{
    float v = o->f48 * o->f4c;
    if (o->mode == 0)
        v *= o->in.Get(o->Now());
    else if (o->mode == 1)
        v *= o->out.Get(o->Now());
    if (o->f80) o->f80->A(v);
}

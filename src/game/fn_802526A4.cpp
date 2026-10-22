#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "game/vtab.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Item { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS1(d) virtual void Begin(); virtual void Step(float); virtual void End(float); virtual void Finish(float); };
extern "C" {
extern S32 lbl_803C5D1C[];
extern char lbl_803D525C[];
extern const F32 lbl_80380A80[];
extern const F32 lbl_80380A84[];
extern const F32 lbl_80380A88[];
int fn_80252904(void*, void*, S32*);
void fn_80253468(void*, void*, int);
}
extern "C" void fn_802526A4(char* o)
{
    for (char* node = F(char*, o, 0); node; node = F(char*, node, 0x14)) {
        Item* it = F(Item*, node, 0);
        if ((F(int, it, 0) & lbl_803C5D1C[1]) == lbl_803C5D1C[0]) {
            int skip = 0;
            if (F(int, it, 0x268) != 0 || F(int, it, 0x250) == 0)
                skip = 1;
            if (skip)
                continue;
        }
        float lim = F(float, lbl_803D525C, 0x1c);
        float t = lbl_80380A80[0];
        float step = F(float, it, 0x7c);
        do {
            float t0 = t;
            t = t + step;
            if (!(t <= lim))
                t = lim;
            float lo = t0;
            float hi = t;
            it->Begin();
            F(int, it, 0x188) = 1;
            for (;;) {
                float dt = t - t0;
                it->Step(dt);
                int h = 0;
                int r = 0;
                if (!(dt <= lbl_80380A80[0]))
                    r = fn_80252904(o, it, &h);
                if (r & 4)
                    goto refine;
                if (t < hi && !(r & 2))
                    goto refine;
                F(int, it, 0x188) = 0;
                if (h)
                    fn_80253468(o, it, h);
                it->End(dt);
                break;
            refine:
                if (hi - lo > lbl_80380A84[0]) {
                    if (r & 4)
                        hi = t;
                    else
                        lo = t;
                    t = (lo + hi) * lbl_80380A88[0];
                    continue;
                }
                F(int, it, 0x188) = 0;
                it->End(dt);
                it->Finish(lim - t);
                return;
            }
        } while (t < lim);
    }
}

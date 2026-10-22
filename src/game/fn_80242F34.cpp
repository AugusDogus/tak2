// ppcdiff-plain: off with moderate random floats the step (min item speed at +0x7c) is tiny against the end time, so the stepping loop runs past the step limit; steered below
// ppcdiff-run: PPC_POKE=a1+0=0x81000000,0x81000014=0,0x81000000=0x82000000,0x8200007c=0x3e800000,0x803D5278=0x3f800000
// ppcdiff-run: PPC_POKE=a1+0=0x81000000,0x81000014=0,0x81000000=0x82000000,0x8200007c=0x3e800000,0x803D5278=0x3f800000 PPC_RETSEQ=fn_80243220=0/2/0/1/0/0
// ppcdiff-run: PPC_POKE=a1+0=0x81000000,0x81000014=0,0x81000000=0x82000000,0x8200007c=0x3e800000,0x803D5278=0x3f800000 PPC_RETSEQ=fn_80243220=2/2/2/2/2/2/2/2/2/2/2/2/2/2/2/2/2/2/2/2/2/2/2/2/2/2/2/2/2/2/2/2
// ppcdiff-run: PPC_POKE=a1+0=0x81000000,0x81000014=0,0x81000000=0x82000000,0x8200007c=0x3e800000,0x803D5278=0x3f800000 PPC_RETSEQ=fn_80243220=1/1/1/1/1/1/1/1/1/1/1/1/1/1/1/1/1/1/1/1/1/1/1/1/1/1/1/1/1/1/1/1
// ppcdiff-run: PPC_POKE=a1+0=0x81000000,0x81000014=0,0x81000000=0x82000000,0x8200007c=0x3e800000,0x803D5278=0x3f800000 PPC_RETSEQ=fn_80243220=3/0/0/0/0/0/0/0/0/0/0/0
// ppcdiff-run: PPC_POKE=a1+0=0x81000000,0x81000014=0x81000100,0x81000100=0x82000100,0x81000114=0,0x81000000=0x82000000,0x8200007c=0x3e800000,0x8200017c=0x3e000000,0x803D5278=0x3f800000 PPC_RETSEQ=fn_80243220=0/2/0/1/0/0
#include "port/types.h"
// ppcdiff-plain: off with moderate random floats the step (min item speed at +0x7c) is tiny against the end time, so the stepping loop runs past the step limit; steered below
#include "game/vtab.h"
#define F(T, p, off) PORT_F(T, p, off)
struct Item { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS1(d) virtual void Begin(); virtual void Step(float); virtual void End(float); virtual void Finish(float); };
extern "C" {
extern const F32 lbl_803808AC[], lbl_803808B0[], lbl_803808B4[], lbl_803808B8[];
extern F32 lbl_803D5278[];
int fn_80243220(void*, int*);
void fn_80245948(void*, int);
}
#define EACH(n, o) for (char* n = F(GP(char), o, 0); n; n = F(GP(char), n, 0x14))
extern "C" void fn_80242F34(char* o)
{
    float mn = lbl_803808AC[0];
    EACH(n, o) {
        float s = F(F32, F(GP(char), n, 0), 0x7c);
        if (!(s >= mn))
            mn = s;
    }
    float end = lbl_803D5278[0];
    float t = lbl_803808B0[0];
    do {
        float t0 = t;
        t = t + mn;
        if (!(t <= end))
            t = end;
        EACH(n, o) {
            Item* it = F(GP(Item), n, 0);
            it->Begin();
            F(S32, it, 0x188) = 1;
        }
        float lo = t0;
        float hi = t;
        for (;;) {
            float d = t - t0;
            EACH(n, o)
                F(GP(Item), n, 0)->Step(d);
            int r = 0;
            int res = 0;
            if (d > lbl_803808B0[0])
                res = fn_80243220(o, &r);
            if ((res == 0 && !(t >= hi)) || (res != 0 && res != 1)) {
                if (hi - lo > lbl_803808B4[0]) {
                    if (res == 2)
                        hi = t;
                    else
                        lo = t;
                    t = (lo + hi) * lbl_803808B8[0];
                    continue;
                }
                EACH(n, o)
                    F(S32, F(GP(char), n, 0), 0x188) = 0;
                float rem = end - t;
                EACH(n, o)
                    F(GP(Item), n, 0)->End(d);
                EACH(n, o)
                    F(GP(Item), n, 0)->Finish(rem);
                return;
            }
            EACH(n, o)
                F(S32, F(GP(char), n, 0), 0x188) = 0;
            if (r)
                fn_80245948(o, r);
            EACH(n, o)
                F(GP(Item), n, 0)->End(d);
            break;
        }
    } while (t < end);
}

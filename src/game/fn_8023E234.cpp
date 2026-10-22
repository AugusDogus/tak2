// ppcdiff-plain: off with random floats the step loop (t += o->f7c until t >= g[0x1c]) runs past the step limit; steered to finite counts
// ppcdiff-run: PPC_POKE=a1+0=0x81000000,0x81000000=0x82000000,0x81000014=0x81000100,0x81000100=0x82000200,0x81000114=0,0x82000094=1,0x8200007c=0x3f800000,0x82000294=1,0x8200027c=0x40400000,0x803D5278=0x41200000
// ppcdiff-run: PPC_POKE=a1+0=0x81000000,0x81000000=0x82000000,0x81000014=0,0x82000094=0
// ppcdiff-run: PPC_POKE=a1+0=0x81000000,0x81000000=0x82000000,0x81000014=0,0x82000094=1,0x8200007c=0x41a00000,0x803D5278=0x41200000
#include "port/types.h"
#include "game/vtab.h"
extern "C" const float lbl_8038061C[];
extern "C" char lbl_803D525C[];
struct Ob {
    char d[0x30];
    VS8(f0)
    VS7(f1)
    virtual void s15(float f);
};
struct Ob2 : Ob { char pad[0x7c - 0x34]; F32 f7c; char pad2[0x94 - 0x80]; S32 c94; };
struct N { GP(Ob2) o; char pad[0x10]; GP(N) next; };
struct L { GP(N) head; };
extern "C" void fn_8023E234(L* l) {
    char* g = lbl_803D525C;
    const F32* z = lbl_8038061C;
    N* n = l->head;
    while (n) {
        Ob2* o = n->o;
        if (o->c94) {
            float hi = *(F32*)(g + 0x1c);
            float v = o->f7c;
            float t = z[0];
            do {
                float d = hi - t;
                if (d > v) d = v;
                o->s15(d);
                t = t + v;
            } while (t < hi);
        }
        n = n->next;
    }
}

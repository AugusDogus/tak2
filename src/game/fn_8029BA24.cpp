// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
#include "game/vtab.h"
struct Rec { char a[0x14]; S32 f14; char b[4]; };
struct S { char a[0x24]; GP(Rec) tab; S32 n; };
extern "C" {
extern S lbl_803D6A08;
void fn_80281F58(void* r);
}
extern "C" Rec* fn_8029BA24(void)
{
    int i = 0;
    S* s = &lbl_803D6A08;
    if (i < s->n) {
        S* q = s;
        int off = 0;
        do {
            char* e = (char*)off;
            e += (int)q->tab;
            if (((Rec*)e)->f14 >= 0) {
                fn_80281F58(e);
                char* e2 = (char*)off;
                e2 += (int)q->tab;
                ((Rec*)e2)->f14 = ((Rec*)e2)->f14 | 0x80000000;
                char* e3 = (char*)q->tab;
                e3 += off;
                return (Rec*)e3;
            }
            i++;
            off += 0x18;
        } while (i < q->n);
    }
    return 0;
}

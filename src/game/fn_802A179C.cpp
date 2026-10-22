#include "port/types.h"
struct O { char pad[0x38]; S32 n38; GP(GP(S32)) p3c; GP(void) p40; GP(void) p44; char pad2[0x7c - 0x48]; GP(void) p7c; GP(void) p80; GP(void) p84; GP(void) p88; GP(void) p8c; GP(void) p90; GP(void) p94; };
extern "C" {
void fn_802A4D94(S32*);
void fn_801BAC74(void*);
void __builtin_delete(void*);
}
extern "C" void fn_802A179C(O* o, int a) {
    if (o->p3c) {
        for (int i = 0; i < o->n38; i++) fn_802A4D94(o->p3c[i]);
        fn_801BAC74(o->p3c);
        o->p3c = 0;
    }
    if (o->p40) { fn_801BAC74(o->p40); o->p40 = 0; }
    if (o->p44) { fn_801BAC74(o->p44); o->p44 = 0; }
    if (o->p7c) { fn_801BAC74(o->p7c); o->p7c = 0; }
    if (o->p80) { fn_801BAC74(o->p80); o->p80 = 0; }
    if (o->p84) { fn_801BAC74(o->p84); o->p84 = 0; }
    if (o->p88) { fn_801BAC74(o->p88); o->p88 = 0; }
    if (o->p8c) { fn_801BAC74(o->p8c); o->p8c = 0; }
    if (o->p90) { fn_801BAC74(o->p90); o->p90 = 0; }
    if (o->p94) { fn_801BAC74(o->p94); o->p94 = 0; }
    if (a & 1) __builtin_delete(o);
}

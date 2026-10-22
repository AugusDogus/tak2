#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
struct O { char pad[8]; signed char b; char pad1[0x28 - 9]; GP(S32) a; GP(unsigned char) t; GP(S32) v; GP(unsigned char) ty; };
extern "C" {
extern const F32 lbl_80384290[];
void fn_801BAC74(int);
}
extern "C" void fn_802ABD80(O* o, int idx)
{
    if (o->t[idx] == 5) {
        int b = o->b;
        int need = 1;
        int p = o->a[idx];
        if (o->ty[b] == 5 && o->v[b] == p)
            need = 0;
        if (need) {
            fn_801BAC74(p);
            *(F32*)((char*)o->a + idx * 4) = lbl_80384290[0];
        }
    }
    int b = o->b;
    int ty = o->ty[b];
    int cur = o->t[idx];
    if (cur != ty) {
        switch (cur) {
        case 1:
            if (ty == 2) {
                S32* v = o->v;
                *(S32*)((char*)v + b * 4) = (int)*(F32*)((char*)v + b * 4);
                o->ty[(signed char)o->b] = cur;
            }
            break;
        case 2:
            if (ty == 1) {
                S32* v = o->v;
                *(F32*)((char*)v + b * 4) = (float)*(S32*)((char*)v + b * 4);
                o->ty[(signed char)o->b] = cur;
            }
            break;
        case 3:
        case 5:
            o->t[idx] = ty;
            break;
        }
    }
}

#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// A script thread: named variables (vars, vty) and a value stack (st, ty); cells are 4 bytes, float or int, with a type byte.
struct Type { U8 v; };
struct Thread { char pad[8]; S8 n; char pad1[0x28 - 9]; GP(F32) vars; GP(Type) vty; GP(F32) st; GP(Type) ty; };
extern "C" void fn_801BAC74(int);
extern "C" void fn_802ABD80(Thread* s, int idx)
{
    if (s->vty[idx].v == 5) {
        int need = 1;
        int p = *(S32*)&s->vars[idx];
        if (s->ty[s->n].v == 5 && *(S32*)&s->st[s->n] == p) need = 0;
        if (need) {
            fn_801BAC74(p);
            s->vars[idx] = 0.0f;
        }
    }
    Type ty = s->ty[s->n];
    int cur = s->vty[idx].v;
    if (cur != ty.v) {
        switch (cur) {
        case 1:
            if (ty.v == 2) {
                int v = (int)s->st[s->n];
                s->st[s->n] = *(float*)&v;
                s->ty[s->n].v = cur;
            }
            break;
        case 2:
            if (ty.v == 1) {
                F32* p = &s->st[s->n];
                *p = (float)*(S32*)p;
                s->ty[s->n].v = cur;
            }
            break;
        case 3:
            s->vty[idx] = ty;
            break;
        case 5:
            s->vty[idx] = ty;
            break;
        }
    }
}

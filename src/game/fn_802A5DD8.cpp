// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
#include "port/types.h"
struct Sub { char pad[0x14]; U32 n; };
struct P { char pad[0x108]; S32 f108; };
struct E { char pad[0x1c]; GP(Sub) s; char pad2[8]; GP(F32) v; GP(U8) t; };
struct O { char pad[0xf0]; GP(E) e[4]; };
extern "C" {
extern int (*lbl_80405840)(P*);
int fn_802A5CE4(P*);
int fn_802A5D24(P*);
int fn_802A5D44(int);
int fn_80275D48(int);
}
extern "C" void fn_802A5DD8(O* o, int idx, int flag)
{
    E* e = o->e[idx];
    if (!e) return;
    for (unsigned j = 0; j < e->s->n; j++) {
        if (flag) {
            int t = e->t[j];
            if (t == 1) {
                P* p = *(GP(P)*)&e->v[j];
                if (fn_802A5CE4(p)) {
                    e->t[j] = 6;
                    S32 n = p->f108;
                    *(S32*)&e->v[j] = n;
                    if (lbl_80405840 && lbl_80405840(p)) {
                        e->t[j] = t;
                        e->v[j] = 0.0f;
                    }
                } else {
                    int q = fn_802A5D24(p);
                    if (q) {
                        e->t[j] = 7;
                        *(S32*)&e->v[j] = q;
                    }
                }
            }
        } else {
            if (e->t[j] == 6) {
                F32* v = e->v;
                int a = *(S32*)&v[j];
                e->t[j] = 1;
                *(S32*)&v[j] = fn_802A5D44(a);
            } else if (e->t[j] == 7) {
                F32* v = e->v;
                int a = *(S32*)&v[j];
                e->t[j] = 1;
                *(S32*)&v[j] = fn_80275D48(a);
            }
        }
    }
}

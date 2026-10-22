#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=1
// ppcdiff-run: PPC_ARGS=a2=2
struct Rec { S32 a, b; S32 flag; S32 d; };
struct T { S32 n; S32 pad; S32 m; GP(Rec) recs; };
struct O { S32 total; char pad[0x10]; GP(T) t; S32 cnt; S32 n; GP(S32) A; GP(S32) B; };
extern "C" void* __builtin_vec_new(unsigned);
extern "C" int fn_80256860(O* o, T* t)
{
    if (o->t == 0 && t != 0) {
        o->A = (S32*)__builtin_vec_new(t->n * 4);
        if (o->A == 0)
            return 0;
        o->B = (S32*)__builtin_vec_new(t->n * 4);
        if (o->B == 0) {
            if (o->A)
                delete[] o->A;
            return 0;
        }
        int j = 0;
        int i = 0;
        int m = t->m;
        int n = t->n;
        int offA = 0;
        int offI = 0;
        int offJ = 0;
        int offM = m * 4;
        int rec = 0;
        if (j < n) {
            do {
                Rec* r = (Rec*)((char*)t->recs + rec);
                if (r->flag != 0) {
                    if (j >= t->m) {
                        if (o->A)
                            delete[] o->A;
                        if (o->B)
                            delete[] o->B;
                        o->B = 0;
                        o->A = 0;
                        return 0;
                    }
                    *(S32*)(offI + (int)o->A) = j;
                    j++;
                    *(S32*)(offJ + (int)o->B) = i;
                    offJ += 4;
                } else {
                    if (m >= n) {
                        if (o->A)
                            delete[] o->A;
                        if (o->B)
                            delete[] o->B;
                        o->B = (S32*)r->flag;
                        o->A = (S32*)r->flag;
                        return 0;
                    }
                    *(S32*)(offA + (int)o->A) = m;
                    m++;
                    *(S32*)(offM + (int)o->B) = i;
                    offM += 4;
                }
                i++;
                offA += 4;
                offI += 4;
                n = t->n;
                rec += 0x10;
            } while (i < n);
        }
        if (j != t->m || m != n) {
            if (o->A)
                delete[] o->A;
            if (o->B)
                delete[] o->B;
            o->B = 0;
            o->A = 0;
            return 0;
        }
        o->t = t;
        o->cnt = t->m;
        o->n = t->n;
        o->total = (t->m * (t->n * 2 - (t->m - 1))) >> 1;
        return 1;
    }
    return 0;
}

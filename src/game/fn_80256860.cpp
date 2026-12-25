// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=1
// ppcdiff-run: PPC_ARGS=a2=2
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
void fn_801BBA44(void*);
unsigned int fn_801BB95C(unsigned int);
typedef struct Ent { S32 a, b, c, d; } Ent;
typedef struct Src { S32 n; S32 pad; S32 m; S32 ents; } Src;
typedef struct Map { S32 total; char pad[0x10]; GP(Src) src; S32 rows; S32 cols; S32 a; S32 b; } Map;
}
extern "C" int fn_80256860(Map *self, Src *src) {
    int i, j, k;
    int oA, oB, oC, oD, oE;
    int flag;
    int zero;
    int mm, nn, t;
    if (self->src != 0 || src == 0) {
        return 0;
    }
    self->a = fn_801BB95C(src->n * 4);
    if (self->a == 0) {
        return 0;
    }
    self->b = fn_801BB95C(src->n * 4);
    if (self->b == 0) {
        if (self->a != 0) {
            fn_801BBA44((void*)self->a);
        }
        return 0;
    }
    i = 0;
    j = src->m;
    k = 0;
    if (k < src->n) {
        zero = 0;
        oA = 0;
        oB = 0;
        oC = 0;
        oE = j * 4;
        oD = 0;
        do {
            flag = *(S32*)(oC + src->ents + 8);
            if (flag != 0) {
                if (i >= src->m) {
                    if (self->a != 0) {
                        fn_801BBA44((void*)self->a);
                    }
                    if (self->b != 0) {
                        fn_801BBA44((void*)self->b);
                    }
                    self->a = zero;
                    self->b = zero;
                    return 0;
                }
                *(S32*)(oB + self->a) = i;
                i++;
                *(S32*)(oD + self->b) = k;
                oD += 4;
            } else {
                if (j >= src->n) {
                    if (self->a != 0) {
                        fn_801BBA44((void*)self->a);
                    }
                    if (self->b != 0) {
                        fn_801BBA44((void*)self->b);
                    }
                    self->a = flag;
                    self->b = flag;
                    return 0;
                }
                *(S32*)(oA + self->a) = j;
                j++;
                *(S32*)(oE + self->b) = k;
                oE += 4;
            }
            k++;
            oA += 4;
            oB += 4;
            oC += 16;
        } while (k < src->n);
    }
    if (i != src->m || j != src->n) {
        if (self->a != 0) {
            fn_801BBA44((void*)self->a);
        }
        if (self->b != 0) {
            fn_801BBA44((void*)self->b);
        }
        self->a = 0;
        self->b = 0;
        return 0;
    }
    self->src = src;
    mm = src->m;
    self->rows = mm;
    t = mm - 1;
    nn = src->n;
    self->cols = nn;
    self->total = (mm * ((nn << 1) - t)) >> 1;
    return 1;
}

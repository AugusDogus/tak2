#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
static inline int& IAt(char* b, int off) { return *(S32*)(b + off); }
struct X { char pad[0x40]; F32 f40, f44, f48; };
struct N { GP(X) x; char pad[0xc]; GP(N) next; };
extern "C" {
extern F32 lbl_803D5FB8[];
extern GP(N)* lbl_803D6A50[];
int fn_8029BD24(int);
void fn_80276990(X*, float);
}
extern "C" void fn_8029CAF4(char* o, int idx) {
    if (fn_8029BD24(idx)) {
        int off = idx * 4;
        int start, end, step;
        int m = IAt(o + 0x2f4, off);
        if (m == 0) {
            end = -1;
            step = -1;
            start = IAt(o + 0x2e0, off) - 1;
        } else if (m == 1) {
            start = 0;
            end = IAt(o + 0x2e0, off);
            step = 1;
        } else {
            end = -1;
            step = -1;
            start = IAt(o + 0x2e0, off) - 1;
        }
        for (int i = start; i != end; ) {
            int next = i + step;
            N* n = ((GP(N)*)IAt((char*)lbl_803D6A50, off))[i];
            for (; n; n = n->next) {
                F32* g = lbl_803D5FB8;
                X* x = n->x;
                fn_80276990(x, -(g[2] * x->f40 + g[6] * x->f44 + g[10] * x->f48 + g[14]));
            }
            i = next;
        }
    }
}

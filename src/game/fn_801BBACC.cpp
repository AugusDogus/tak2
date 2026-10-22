#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "game/slist.h"
struct L : SList {
    void Chain(char* p, int count, int stride) {
        for (int i = 0; i < count; i++) {
            char* np;
            if (i == 0) {
                head = p;
                if (i == count - 1) { Next(p) = 0; np = p + stride; }
                else { np = p + stride; Next(p) = np; }
            } else if (i == count - 1) {
                Next(p) = 0;
                tail = p;
                np = p + stride;
            } else {
                np = p + stride;
                Next(p) = np;
            }
            p = np;
        }
    }
};
extern "C" void fn_801BBACC(L* l, char* p, int count, int stride) { l->Chain(p, count, stride); }

#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "game/ilist.h"
struct L : IList {
    void Chain(char* p, int count, int stride) {
        for (int i = 0; i < count; i++) {
            char* nx = p + stride;
            if (i == 0) {
                head = p;
                Prev(p) = 0;
                Next(p) = nx;
            } else if (i == count - 1) {
                tail = p;
                Prev(p) = p - stride;
                Next(p) = 0;
            } else {
                Prev(p) = p - stride;
                Next(p) = nx;
            }
            p = nx;
        }
    }
};
extern "C" void fn_801B7890(L* l, char* p, int count, int stride) { l->Chain(p, count, stride); }

#include "port/types.h"
struct H { char pad[8]; GP(H) next; };
extern "C" H* lbl_80405F34;
extern "C" int fn_801BA270(H* h) {
    for (H* p = lbl_80405F34; p; p = p->next) {
        if (h == p) return 1;
    }
    return 0;
}

#include "port/types.h"
extern "C" { int fn_801B6580(void*, void*, void*, void*, int, float); int fn_801B66EC(void*, void*, void*, void*, int, int, float); }
extern "C" int fn_801B6534(void* a, void* b, void* c, void* d, int mode, int e, float pf1) {
    switch (mode) {
    case 0: return fn_801B6580(a, b, c, d, e, pf1);
    case 1: return fn_801B66EC(a, b, c, d, 0, e, pf1);
    default: return 0;
    }
}

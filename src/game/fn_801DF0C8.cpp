#include "port/types.h"
extern "C" { void* fn_802AB73C(void*, void*, S32*); void fn_801BBA44(void*); }
extern "C" void fn_801DF0C8(void* a, void* b) {
    int k;
    void* r = fn_802AB73C(a, b, &k);
    if (k && r) fn_801BBA44(r);
}

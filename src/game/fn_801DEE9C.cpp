#include "port/types.h"
extern "C" { void fn_802AB6B8(void*, void*); void* fn_802AB73C(void*, void*, S32*); void fn_801BBA44(void*); }
extern "C" void fn_801DEE9C(void* a, void* b) {
    int k;
    fn_802AB6B8(a, b);
    void* r = fn_802AB73C(a, b, &k);
    if (k && r) fn_801BBA44(r);
}

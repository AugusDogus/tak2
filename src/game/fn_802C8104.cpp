#include "port/types.h"
extern "C" void fn_80274C38(void*, int);
struct Holder { GP(void) obj; };
// Release the held object.
extern "C" void fn_802C8104(Holder* h)
{
    if (h->obj) {
        fn_80274C38(h->obj, 0);
        h->obj = 0;
    }
}

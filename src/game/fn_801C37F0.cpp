#include "port/types.h"
extern "C" {
extern char lbl_8037A684[];
void fn_801C1B80(void*, const char*, ...);   // info
}
struct Ring { GP(S32) data; S32 count; };
struct RingRef {
    GP(Ring) r;
    S32 owns;
    int Get(int i) const {
        int n = r->count;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return r->data[i];
    }
};
struct Mgr { S32 cur; S32 on; RingRef ring; S32 sel; };
// Log, then select the default element.
extern "C" int fn_801C37F0(Mgr* o)
{
    fn_801C1B80(o, lbl_8037A684);
    o->sel = o->ring.Get(0);
    return 1;
}

#include "port/types.h"
extern "C" {
extern char lbl_8037A684[];
void CmdCon__PrintNotify(void*, const char*, ...);   // info
}
struct Ring { GP(S32) data; S32 count; };
struct RingRef {
    GP(Ring) r;
    S32 owns;
    S32& Get(int i) const {
        Ring* q = r;
        int n = q->count;
        while (i < 0) i += n;
        if (n <= i) do i -= n; while (i >= n);
        return q->data[i];
    }
};
struct Mgr { S32 cur; S32 on; RingRef ring; S32 sel; };
// Log, then select the default element.
extern "C" int Cmd_end(Mgr* o)
{
    CmdCon__PrintNotify(o, lbl_8037A684);
    o->sel = o->ring.Get(0);
    return 1;
}

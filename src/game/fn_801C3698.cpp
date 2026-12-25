#include "port/types.h"
extern "C" {
extern char lbl_8037A684[];
void CmdCon__PrintNotify(void*, const char*, ...);   // info
}
struct Ring { GP(GP(char)) data; S32 count; };   // ring of context names
struct RingRef {
    GP(Ring) r;
    S32 owns;
    GP(char)& Get(int i) const {
        Ring* q = r;
        int n = q->count;
        while (i < 0) i += n;
        if (n <= i) {
            do i -= n; while (i >= n);
        }
        return q->data[i];
    }
};
struct Mgr { S32 cur; S32 on; RingRef ring; GP(char) sel; };
// Select the default element.
extern "C" int Cmd_global(Mgr* o)
{
    o->sel = o->ring.Get(0);
    CmdCon__PrintNotify(o, lbl_8037A684);
    return 1;
}

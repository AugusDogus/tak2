#include "port/types.h"
extern "C" {
extern char lbl_8037A69C[], lbl_8037A6AC[], lbl_8037A6BC[], lbl_8037A6D4[];
void CmdCon__Print(void*, const char*, ...);   // message
void CmdCon__PrintNotify(void*, const char*, ...);   // info
void CmdCon__PrintError(void*, const char*, ...);   // warning
int fn_801C1F04(void*, const char*);     // select by name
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
// "select" command: without a name report whether the default element is selected; otherwise
// select the named one (info or warning).
extern "C" int Cmd_context(Mgr* o, const char* cmd, const char* name)
{
    if (!name[0]) {
        if (o->sel == o->ring.Get(0)) CmdCon__Print(o, lbl_8037A69C);   // "Global context."
        else CmdCon__Print(o, lbl_8037A6AC, (char*)o->sel);   // "Context '%s'.": the original passes sel (r5, loaded for the compare)
        return 1;
    }
    int r = fn_801C1F04(o, name);
    if (r) CmdCon__PrintNotify(o, lbl_8037A6BC, name);
    else CmdCon__PrintError(o, lbl_8037A6D4, name);
    return r;
}
